#include "game.h"

/* The SH-4 store queues. A store into the window 0xe0000000..0xe3ffffff fills its bytes of one of two queues
 * (address bit 5 picks the queue) and reaches RAM at the same offset. pref sends a queue to its 32-byte RAM block:
 * the bytes stored since the queue last held a block are written, the others are copied from the block the queue
 * held before (left as they are when it held none). src marks bytes a callee stored itself: they already hold
 * their value in RAM, so pref does not overwrite them. */
typedef struct SqQueues {
    u32 from[2];        /* RAM block each queue held last (0 = none) */
    u32 marked[2];      /* bit j set: byte j was stored since then */
    u8 bytes[2][32];
    u32 src[2][32];     /* RAM address a callee stored the byte at (0 = none) */
} SqQueues;

static u32 sq_in(u32 a)
{
    return a - 0xe0000000u < 0x04000000u;
}

/* The RAM address of window address a. */
static u32 sq_ram(u32 a)
{
    return ((0x8cu << 24) | (a & 0x00ffffffu));
}

/* The RAM block that the queue block containing a is sent to. */
static u32 sq_block(u32 a)
{
    return sq_ram(a & 0xffffffe0u);
}

static void sq_clear_src(SqQueues *q, u32 k)
{
    u32 j;
    for (j = 0; j < 32u; j++) {
        q->src[k][j] = 0;
    }
}

/* The queue for block b last held b: its marks are cleared. */
static void sq_held(SqQueues *q, u32 b)
{
    u32 k;
    if (sq_in(b)) {
        k = (b >> 5) & 1u;
        q->from[k] = sq_block(b);
        q->marked[k] = 0;
        sq_clear_src(q, k);
    }
}

static void sq_start(SqQueues *q, u32 p)
{
    u32 k;
    u32 line = p & 0xffffffe0u;
    u32 b;
    for (k = 0; k < 2u; k++) {
        q->from[k] = 0;
        q->marked[k] = 0;
        sq_clear_src(q, k);
    }
    if (sq_in(line)) {
        sq_held(q, line - 0x40u);
        sq_held(q, line - 0x20u);
        /* The bytes below p in its line are the stream's earlier stores: they stay as they are. */
        for (b = line; b < p; b++) {
            q->src[(b >> 5) & 1u][b & 31u] = sq_ram(b);
        }
    }
}

/* A store of n bytes of v at a fills the matching bytes of the queue. */
static void sq_put(SqQueues *q, u32 a, u32 n, u32 v)
{
    u32 i;
    u32 k;
    for (i = 0; i < n; i++) {
        if (sq_in(a + i)) {
            k = ((a + i) >> 5) & 1u;
            q->marked[k] |= 1u << ((a + i) & 31u);
            q->bytes[k][(a + i) & 31u] = (u8)(v >> (8u * i));
            q->src[k][(a + i) & 31u] = 0;
        }
    }
}

static f32 u32_to_f32(u32 x)
{
    union { u32 u; f32 f; } b;
    b.u = x;
    return b.f;
}

static u32 f32_bits(f32 v)
{
    union { u32 u; f32 f; } b;
    b.f = v;
    return b.u;
}

static f32 f_abs(f32 v)
{
    return u32_to_f32(f32_bits(v) & 0x7fffffffu);
}

static void sq_store32(SqQueues *q, u32 a, u32 v)
{
    *(u32 *)(uintptr_t)sq_ram(a) = v;
    sq_put(q, a, 4u, v);
}

static void sq_storef32(SqQueues *q, u32 a, f32 v)
{
    *(f32 *)(uintptr_t)sq_ram(a) = v;
    sq_put(q, a, 4u, f32_bits(v));
}

/* pref: sends the queue of block a to its RAM block. */
static void sq_pref(SqQueues *q, u32 a)
{
    u8 block[32];
    u32 k;
    u32 to;
    u32 from;
    u32 j;

    if (!sq_in(a)) {
        return;
    }
    k = (a >> 5) & 1u;
    to = sq_block(a);
    from = q->from[k] ? q->from[k] : to;
    for (j = 0; j < 32u; j++) {
        if ((q->marked[k] >> j) & 1u) {
            block[j] = q->bytes[k][j];
        } else if (q->src[k][j]) {
            block[j] = (q->src[k][j] != to + j) ? *(u8 *)(uintptr_t)q->src[k][j] : 0;
        } else {
            block[j] = (from != to) ? *(u8 *)(uintptr_t)(from + j) : 0;
        }
    }
    for (j = 0; j < 32u; j++) {
        if (((q->marked[k] >> j) & 1u) || (q->src[k][j] ? q->src[k][j] != to + j : from != to)) {
            *(u8 *)(uintptr_t)(to + j) = block[j];
        }
    }
    q->from[k] = to;
    q->marked[k] = 0;
    sq_clear_src(q, k);
}

/* A call that moved the queue pointer from p to r held the blocks in between. */
static void sq_moved(SqQueues *q, u32 p, u32 r)
{
    u32 b;
    if (!sq_in(p) || r <= p || r - p > 0x1000u) {
        return;
    }
    for (b = p & 0xffffffe0u; b < r; b += 0x20u) {
        sq_held(q, b);
    }
}

/* The callee stored the bytes of mask (bit j = byte a + j) through a: those in the window are its own. */
static void sq_mark_callee(SqQueues *q, u32 a, u32 mask)
{
    u32 j;
    u32 b;
    u32 k;
    for (j = 0; j < 32u; j++) {
        b = a + j;
        if (!(((mask >> j) & 1u) && sq_in(b))) {
            continue;
        }
        k = (b >> 5) & 1u;
        q->marked[k] &= ~(1u << (b & 31u));
        q->src[k][b & 31u] = sq_ram(b);
    }
}

/* Writes a 4-float record at the store queue from the ray between two points, calls Lib_VtxLerpPos with the ray
 * parameter t, then stores the record's last word and prefetches the next slot. */
void Lib_ClipStripEmitNearRay(void *a, void *b, void *colorA, void *colorB)
{
    u32 param_1 = (u32)(uintptr_t)a;
    u32 param_r5 = (u32)(uintptr_t)b;
    u32 param_2 = (u32)(uintptr_t)colorA;
    u32 param_3 = (u32)(uintptr_t)colorB;
    SqQueues sq;
    const f32 *from = (const f32 *)(uintptr_t)param_1;
    const f32 *to = (const f32 *)(uintptr_t)param_2;
    u32 caller_r13 = sh4_r(13);
    u32 queue_addr = sh4_r(14);
    u32 sent_addr;
    f32 near_z;
    f32 inv_near_z;
    f32 dx;
    f32 t;
    f32 dy;
    f32 dz;

    sq_start(&sq, queue_addr);
    dx = from[0] - to[0];
    near_z = g_nearZ;
    inv_near_z = g_invNearZ;
    if (f_abs(dx) > 1e-6f) {
        t = (from[0] - near_z) / dx;
    } else {
        t = 1.0f;
    }

    sq_storef32(&sq, queue_addr, near_z);
    sq_storef32(&sq, queue_addr + 12u, inv_near_z);
    dy = to[1] * to[0] - from[1];
    dz = to[2] * to[0] - from[2];
    sq_storef32(&sq, queue_addr + 4u, sh4_fmac(t, dy, from[1]) * inv_near_z);
    sq_storef32(&sq, queue_addr + 8u, sh4_fmac(t, dz, from[2]) * inv_near_z);

    sh4_set_r(13, queue_addr);
    sent_addr = sh4_r(14);
    sq_mark_callee(&sq, queue_addr, 0xfff00000u);
    Lib_VtxLerpPos((s32)queue_addr, param_r5, param_3, t);
    sq_moved(&sq, sent_addr, sh4_r(14));
    queue_addr = sh4_r(14);

    sq_store32(&sq, queue_addr, 0xe0000000u);
    queue_addr += 16u;
    sq_storef32(&sq, queue_addr, g_vtxAlpha);
    sq_pref(&sq, queue_addr);
    queue_addr += 16u;

    sh4_set_r(13, caller_r13);
    sh4_set_r(14, queue_addr);
}
