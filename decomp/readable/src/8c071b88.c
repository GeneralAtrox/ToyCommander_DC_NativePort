#include "game.h"

/* The two SH-4 store queues. A store into the window 0xe0000000..0xe3ffffff lands in memory and fills its byte of
 * one queue (address bit 5 picks the queue). A pref sends the queue's 32-byte block to memory: the bytes stored
 * since stay as stored, the others come from the block the queue last held. Blocks are named by their canonical
 * window address (the low 24 bits select the RAM byte). */
typedef struct StoreQueues {
    u32 from[2];       /* block each queue last held (0 = none) */
    u32 stored[2];     /* bit i: byte i of the queue was stored by us since its last pref */
    u8 bytes[2][32];   /* the bytes we stored */
    u32 source[2][32]; /* nonzero: byte i was stored by a callee at this address */
} StoreQueues;

static int sq_in_window(u32 addr)
{
    return addr - 0xe0000000u < 0x04000000u;
}

static u32 sq_queue(u32 addr)
{
    return (addr >> 5) & 1u;
}

/* The RAM address the window address addr maps to (RAM is the 16 MB area holding the game's globals). */
static u32 sq_canon(u32 addr)
{
    u32 ram = (u32)(uintptr_t)&g_vtxAlpha & 0xff000000u;

    return ram | (addr & 0x00ffffffu);
}

static void sq_clear_sources(StoreQueues *sq, u32 q)
{
    u32 j;

    for (j = 0; j < 32u; j++) {
        sq->source[q][j] = 0;
    }
}

/* The queue of the block at `block` now holds that block. */
static void sq_hold_block(StoreQueues *sq, u32 block)
{
    u32 q;

    if (!sq_in_window(block)) {
        return;
    }
    q = sq_queue(block);
    sq->from[q] = sq_canon(block & 0xffffffe0u);
    sq->stored[q] = 0;
    sq_clear_sources(sq, q);
}

static void sq_put(StoreQueues *sq, u32 addr, u32 n, u32 value);

/* The queues at entry hold the two blocks before the write pointer's block. */
static void sq_start(StoreQueues *sq, u32 write_ptr)
{
    u32 block = write_ptr & 0xffffffe0u;
    u32 addr;

    sq->from[0] = 0;
    sq->from[1] = 0;
    sq->stored[0] = 0;
    sq->stored[1] = 0;
    sq_clear_sources(sq, 0);
    sq_clear_sources(sq, 1);
    if (sq_in_window(block)) {
        sq_hold_block(sq, block - 0x40u);
        sq_hold_block(sq, block - 0x20u);
    }
    /* The bytes below the pointer in its block are the stream's earlier stores. */
    for (addr = block; addr < write_ptr; addr++) {
        sq_put(sq, addr, 1u, *(const u8 *)(uintptr_t)addr);
    }
}

/* Records a store of n bytes of value at addr. */
static void sq_put(StoreQueues *sq, u32 addr, u32 n, u32 value)
{
    u32 i;
    u32 b;

    for (i = 0; i < n; i++) {
        b = addr + i;
        if (sq_in_window(b)) {
            sq->stored[sq_queue(b)] |= 1u << (b & 31u);
            sq->bytes[sq_queue(b)][b & 31u] = (u8)(value >> (8u * i));
            sq->source[sq_queue(b)][b & 31u] = 0;
        }
    }
}

static void sq_store_u32(StoreQueues *sq, u32 *dst, u32 value)
{
    *dst = value;
    sq_put(sq, (u32)(uintptr_t)dst, 4u, value);
}

static void sq_store_f32(StoreQueues *sq, f32 *dst, f32 value)
{
    union {
        u32 u;
        f32 f;
    } bits;

    bits.f = value;
    *dst = value;
    sq_put(sq, (u32)(uintptr_t)dst, 4u, bits.u);
}

/* A callee stored the bytes of mask (bit j: byte addr + j) itself. */
static void sq_mark_callee(StoreQueues *sq, u32 addr, u64 mask)
{
    u32 j;
    u32 b;

    for (j = 0; j < 64u; j++) {
        b = addr + j;
        if (!((mask >> j) & 1u) || !sq_in_window(b)) {
            continue;
        }
        sq->stored[sq_queue(b)] &= ~(1u << (b & 31u));
        sq->source[sq_queue(b)][b & 31u] = sq_canon(b);
    }
}

/* pref on the block at addr. */
static void sq_pref(StoreQueues *sq, u32 addr)
{
    u8 data[32];
    u32 q;
    u32 to;
    u32 from;
    u32 src;
    u32 j;
    u8 *block;

    if (!sq_in_window(addr)) {
        return;
    }
    q = sq_queue(addr);
    to = sq_canon(addr & 0xffffffe0u);
    from = sq->from[q] ? sq->from[q] : to;
    block = (u8 *)(uintptr_t)to;
    for (j = 0; j < 32u; j++) {
        src = sq->source[q][j];
        if ((sq->stored[q] >> j) & 1u) {
            data[j] = sq->bytes[q][j];
        } else if (src) {
            data[j] = src != to + j ? *(const u8 *)(uintptr_t)src : 0;
        } else {
            data[j] = from != to ? ((const u8 *)(uintptr_t)from)[j] : 0;
        }
    }
    for (j = 0; j < 32u; j++) {
        src = sq->source[q][j];
        if (((sq->stored[q] >> j) & 1u) || (src ? src != to + j : from != to)) {
            block[j] = data[j];
        }
    }
    sq->from[q] = to;
    sq->stored[q] = 0;
    sq_clear_sources(sq, q);
}

/* The write pointer moved from before to after (a callee advanced it): the blocks passed are now held. */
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

/* Emits the textured TA vertex where the edge a-b crosses the near plane (depth == g_nearZ): the position is
 * lerped at t and projected with 1/g_nearZ, the attributes are lerped by Lib_VtxLerpTexAttr; then a vertex
 * header with g_vtxAlpha follows. attrB holds the second position (depth, x, y); posB is the first attribute
 * record. r14 moves past two TA blocks. */
void Lib_VtxEmitTexNearCross(const LibClipPos *posA, const LibClipPos *posB, const LibClipTexAttr *attrB, const LibClipTexAttr *attrA)
{
    const LibClipPos *b = (const LibClipPos *)(const void *)attrB;
    u32 saved_r13 = sh4_r(13);
    u32 write_ptr = sh4_r(14);
    u32 before_call;
    LibPvrVertexTexF *out = (LibPvrVertexTexF *)(uintptr_t)write_ptr;
    StoreQueues sq;
    f32 dDepth;
    f32 t;
    f32 invNear = g_invNearZ;
    f32 nearZ = g_nearZ;
    f32 bDepth;
    f32 xDiff;
    f32 yDiff;

    sq_start(&sq, write_ptr);
    dDepth = posA->depth - b->depth;
    if (f_abs(dDepth) > 1e-6f) {
        t = (posA->depth - nearZ) / dDepth;
    } else {
        t = 1.0f;
    }

    sq_store_f32(&sq, (f32 *)(void *)&out->pcw, nearZ);
    sq_store_f32(&sq, &out->z, invNear);

    bDepth = b->depth;
    xDiff = b->x * bDepth - posA->x;
    yDiff = b->y * bDepth - posA->y;
    sq_store_f32(&sq, &out->x, sh4_fmac(t, xDiff, posA->x) * invNear);
    /* posA->y is read again after the store, as the original does. */
    sq_store_f32(&sq, &out->y, sh4_fmac(t, yDiff, posA->y) * invNear);

    sh4_set_r(13, write_ptr);
    before_call = sh4_r(14);
    /* The callee stores bytes 0x10..0x17, 0x24..0x2f and 0x34..0x3f of the vertex. */
    sq_mark_callee(&sq, write_ptr, 0xfff0fff000ff0000ull);
    Lib_VtxLerpTexAttr(out, (const LibClipTexAttr *)(const void *)posB, attrA, t);
    sq_moved(&sq, before_call, sh4_r(14));
    write_ptr = sh4_r(14);

    out = (LibPvrVertexTexF *)(uintptr_t)write_ptr;
    sq_store_u32(&sq, &out->pcw, PVR_PCW_VERTEX);
    sq_pref(&sq, write_ptr);

    sq_store_f32(&sq, &out->base_a, g_vtxAlpha);
    sq_pref(&sq, write_ptr + PVR_VERTEX_SIZE);

    sh4_set_r(13, saved_r13);
    sh4_set_r(14, write_ptr + PVR_VERTEX_SIZE * 2u);
}
