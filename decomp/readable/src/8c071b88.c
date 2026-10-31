#include "game.h"

/* The two SH-4 store queues. A store into the window 0xe0000000..0xe3ffffff lands in memory and marks its byte in
 * one of the queues (address bit 5 picks the queue). A pref sends the queue's 32-byte block to memory: the bytes
 * stored since the last pref stay, the others take the block the queue last held. */
typedef struct StoreQueues {
    u32 from[2];   /* window address of the block each queue last held (0 = none) */
    u32 keep[2];   /* bit i: byte i of the queue's block was stored (by us or the callee) since its last pref */
} StoreQueues;

static int sq_in_window(u32 addr)
{
    return addr - 0xe0000000u < 0x04000000u;
}

static u32 sq_queue(u32 addr)
{
    return (addr >> 5) & 1u;
}

/* The queue of the block at `block` now holds that block (its stored bytes are forgotten). */
static void sq_hold_block(StoreQueues *sq, u32 block)
{
    if (sq_in_window(block)) {
        sq->from[sq_queue(block)] = block & 0xffffffe0u;
        sq->keep[sq_queue(block)] = 0;
    }
}

/* The queues at entry hold the two blocks before the write pointer's block. */
static void sq_start(StoreQueues *sq, u32 write_ptr)
{
    u32 block = write_ptr & 0xffffffe0u;

    sq->from[0] = 0;
    sq->from[1] = 0;
    sq->keep[0] = 0;
    sq->keep[1] = 0;
    if (sq_in_window(block)) {
        sq_hold_block(sq, block - 0x40u);
        sq_hold_block(sq, block - 0x20u);
    }
}

/* The write pointer moved from `before` to `after` (a callee advanced it): the blocks passed are now held. */
static void sq_moved(StoreQueues *sq, u32 before, u32 after)
{
    u32 block;

    if (!sq_in_window(before) || after <= before || after - before > 0x1000u) {
        return;
    }
    for (block = before & 0xffffffe0u; block < after; block += 0x20u) {
        sq_hold_block(sq, block);
    }
}

/* Marks n bytes at addr as stored: a later pref must not overwrite them. */
static void sq_mark_stored(StoreQueues *sq, u32 addr, u32 n)
{
    u32 i;

    for (i = 0; i < n; i++) {
        if (sq_in_window(addr + i)) {
            sq->keep[sq_queue(addr + i)] |= 1u << ((addr + i) & 31u);
        }
    }
}

/* pref on the block at addr: its bytes not stored since the last pref take the block the queue last held. */
static void sq_pref(StoreQueues *sq, u32 addr)
{
    u32 q;
    u32 block;
    u32 from;
    u32 j;

    if (!sq_in_window(addr)) {
        return;
    }
    q = sq_queue(addr);
    block = addr & 0xffffffe0u;
    from = sq->from[q] ? sq->from[q] : block;
    if (from != block) {
        for (j = 0; j < 32u; j++) {
            if (!((sq->keep[q] >> j) & 1u)) {
                ((u8 *)(uintptr_t)block)[j] = ((const u8 *)(uintptr_t)from)[j];
            }
        }
    }
    sq->from[q] = block;
    sq->keep[q] = 0;
}

static f32 f_abs(f32 x)
{
    union {
        u32 u;
        f32 f;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* Writes one textured TA vertex at the write pointer r14, with its colour and texture attributes lerped between
 * the two clip attributes at the clip-plane intersection t (where the edge a-b crosses g_nearZ). The vertex is
 * written in TA order: pcw, position, then the attributes by Lib_VtxLerpTexAttr; r14 moves past the two blocks. */
void Lib_VtxEmitTexNearCross(const LibClipPos *posA, const LibClipPos *posB, const LibClipTexAttr *attrB, const LibClipTexAttr *attrA)
{
    u32 param_1 = (u32)(uintptr_t)posA;
    u32 param_r5 = (u32)(uintptr_t)posB;
    u32 param_2 = (u32)(uintptr_t)attrB;
    u32 param_3 = (u32)(uintptr_t)attrA;
    const Vec3 *a = (const Vec3 *)(uintptr_t)param_1;
    const Vec3 *b = (const Vec3 *)(uintptr_t)param_2;
    u32 saved_r13 = sh4_r(13);
    u32 write_ptr = sh4_r(14);
    u32 before_call;
    LibPvrVertexTexF *out;
    StoreQueues sq;
    f32 dx;
    f32 t;
    f32 yDiff;
    f32 yLerp;
    f32 zDiff;
    f32 zLerp;

    sq_start(&sq, write_ptr);
    dx = a->x - b->x;
    if (f_abs(dx) > 1e-6f) {
        t = (a->x - g_nearZ) / dx;
    } else {
        t = 1.0f;
    }

    out = (LibPvrVertexTexF *)(uintptr_t)write_ptr;
    *(f32 *)&out->pcw = g_nearZ;
    sq_mark_stored(&sq, write_ptr, 4u);
    out->z = g_invNearZ;
    sq_mark_stored(&sq, write_ptr + 0xcu, 4u);

    yDiff = b->y * b->x - a->y;
    yLerp = sh4_fmac(t, yDiff, a->y);
    out->x = yLerp * g_invNearZ;
    sq_mark_stored(&sq, write_ptr + 0x4u, 4u);

    zDiff = b->z * b->x - a->z;
    zLerp = sh4_fmac(t, zDiff, a->z);
    out->y = zLerp * g_invNearZ;
    sq_mark_stored(&sq, write_ptr + 0x8u, 4u);

    sh4_set_r(13, write_ptr);
    before_call = sh4_r(14);
    /* The callee stores its colour and texture words (0x10..0x17, 0x24..0x2f, 0x34..0x3f) through the pointer. */
    sq_mark_stored(&sq, write_ptr + 0x10u, 8u);
    sq_mark_stored(&sq, write_ptr + 0x24u, 12u);
    sq_mark_stored(&sq, write_ptr + 0x34u, 12u);
    Lib_VtxLerpTexAttr(out,
                       (const LibClipTexAttr *)(uintptr_t)param_r5,
                       (const LibClipTexAttr *)(uintptr_t)param_3,
                       t);
    sq_moved(&sq, before_call, sh4_r(14));
    write_ptr = sh4_r(14);

    out = (LibPvrVertexTexF *)(uintptr_t)write_ptr;
    out->pcw = PVR_PCW_VERTEX;
    sq_mark_stored(&sq, write_ptr, 4u);
    sq_pref(&sq, write_ptr);

    out->base_a = g_vtxAlpha;
    sq_mark_stored(&sq, write_ptr + 0x20u, 4u);
    sq_pref(&sq, write_ptr + 0x20u);

    sh4_set_r(13, saved_r13);
    sh4_set_r(14, write_ptr + PVR_VERTEX_SIZE * 2u);
}
