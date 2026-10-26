#include "game.h"

/* The SH-4 store queues. A store into the window 0xe0000000..0xe3ffffff fills its bytes of one of two queues
 * (address bit 5 picks the queue) and reaches memory at the same address. pref sends a queue to its 32-byte
 * block: the bytes stored since the queue last held a block are written, and the rest are copied from the block
 * the queue held before (left as they are when it held none). */
typedef struct SqQueues {
    u32 from[2];     /* block each queue held last (0 = none) */
    u32 marked[2];   /* bit j set: byte j was stored since then */
    u8 bytes[2][32];
} SqQueues;

static u32 sq_in(u32 a)
{
    return a - 0xe0000000u < 0x04000000u;
}

/* The window block that holds address a. */
static u32 sq_block(u32 a)
{
    return (a & 0x00ffffe0u) | 0xe0000000u;
}

/* The queue for block b last held b: its marks are cleared. */
static void sq_held(SqQueues *q, u32 b)
{
    if (sq_in(b)) {
        q->from[(b >> 5) & 1u] = sq_block(b);
        q->marked[(b >> 5) & 1u] = 0;
    }
}

static void sq_start(SqQueues *q, u32 p)
{
    q->from[0] = 0;
    q->from[1] = 0;
    q->marked[0] = 0;
    q->marked[1] = 0;
    p &= 0xffffffe0u;
    if (sq_in(p)) {
        sq_held(q, p - 0x40u);
        sq_held(q, p - 0x20u);
    }
}

static void sq_mark(SqQueues *q, u32 a, u32 n, u32 v)
{
    u32 i;
    for (i = 0; i < n; i++) {
        if (sq_in(a + i)) {
            u32 k = ((a + i) >> 5) & 1u;
            q->marked[k] |= 1u << ((a + i) & 31u);
            q->bytes[k][(a + i) & 31u] = (u8)(v >> (8u * i));
        }
    }
}

static u32 f32_bits(f32 v)
{
    union { u32 u; f32 f; } b;
    b.f = v;
    return b.u;
}

static f32 f_abs(f32 v)
{
    union { u32 u; f32 f; } b;
    b.f = v;
    b.u &= 0x7fffffffu;
    return b.f;
}

static void sq_store32(SqQueues *q, u32 a, u32 v)
{
    *(u32 *)(uintptr_t)a = v;
    sq_mark(q, a, 4u, v);
}

static void sq_storef32(SqQueues *q, u32 a, f32 v)
{
    *(f32 *)(uintptr_t)a = v;
    sq_mark(q, a, 4u, f32_bits(v));
}

/* pref: sends the queue of block a to memory. */
static void sq_pref(SqQueues *q, u32 a)
{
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
            *(u8 *)(uintptr_t)(to + j) = q->bytes[k][j];
        } else if (from != to) {
            *(u8 *)(uintptr_t)(to + j) = *(u8 *)(uintptr_t)(from + j);
        }
    }
    q->from[k] = to;
    q->marked[k] = 0;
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

/* Writes a 4-float record at the store queue from the ray between two points, calls fn_8c074e08 with the ray
 * parameter t, then stores the record's last word and prefetches the next slot. */
void fn_8c0716b4(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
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
    fn_8c074e08((s32)queue_addr, param_r5, param_3, t);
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
