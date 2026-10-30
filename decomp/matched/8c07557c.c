#include "tc_rt.h"

/* The SH-4 store queues: a store in the window 0xe0000000..0xe3ffffff lands in RAM and fills its bytes of queue
 * (address bit 5); pref @a sends a's queue to a's RAM block: the bytes stored since, the rest from the block the
 * queue last held. */
typedef struct { u32 from[2]; u32 marked[2]; u8 bytes[2][32]; } SqQueues;
static u32 sq_in(u32 a) { return a - 0xe0000000u < 0x04000000u; }
static void sq_held(SqQueues *q, u32 b)
{
    if (sq_in(b)) { q->from[(b >> 5) & 1u] = 0x8c000000u | (b & 0x00ffffe0u); q->marked[(b >> 5) & 1u] = 0; }
}
static void sq_start(SqQueues *q, u32 p)
{
    q->from[0] = 0; q->from[1] = 0; q->marked[0] = 0; q->marked[1] = 0;
    p &= 0xffffffe0u;
    if (sq_in(p)) { sq_held(q, p - 0x40u); sq_held(q, p - 0x20u); }
}
static void sq_put(SqQueues *q, u32 a, u32 n, u32 v)
{
    u32 i;
    for (i = 0; i < n; i++)
        if (sq_in(a + i)) {
            q->marked[((a + i) >> 5) & 1u] |= 1u << ((a + i) & 31u);
            q->bytes[((a + i) >> 5) & 1u][(a + i) & 31u] = (u8)(v >> (8u * i));
        }
}
/* A store that also fills its bytes of queue. */
static void sq_wr8(SqQueues *q, u32 a, u8 v) { wr8(a, v); sq_put(q, a, 1u, v); }
static void sq_wr16(SqQueues *q, u32 a, u16 v) { wr16(a, v); sq_put(q, a, 2u, v); }
static void sq_wr32(SqQueues *q, u32 a, u32 v) { wr32(a, v); sq_put(q, a, 4u, v); }
static void sq_wrf32(SqQueues *q, u32 a, f32 v) { union { u32 u; f32 f; } b; b.f = v; wrf32(a, v); sq_put(q, a, 4u, b.u); }
static void sq_pref(SqQueues *q, u32 a)
{
    u8 b[32];
    u32 k, to, from, j;
    if (!sq_in(a)) return;
    k = (a >> 5) & 1u;
    to = 0x8c000000u | (a & 0x00ffffe0u);
    from = q->from[k] ? q->from[k] : to;
    for (j = 0; j < 32u; j++)
        b[j] = ((q->marked[k] >> j) & 1u) ? q->bytes[k][j] : from != to ? rd8(from + j) : 0;
    for (j = 0; j < 32u; j++)
        if (((q->marked[k] >> j) & 1u) || from != to) wr8(to + j, b[j]);   /* a's own bytes stay as they are */
    q->from[k] = to;
    q->marked[k] = 0;
}
static void sq_moved(SqQueues *q, u32 p, u32 r)
{
    u32 b;
    if (!sq_in(p) || r <= p || r - p > 0x1000u) return;
    for (b = p & 0xffffffe0u; b < r; b += 0x20u) sq_held(q, b);
}

void fn_8c07557c(u32 param_1)
{
    u32 r0 = 0, r2 = 0, r5 = 0, r6 = 0, r7 = 0, r14 = 0, t = 0;
    SqQueues sq;
    sq_start(&sq, sh4_r(14));
    r14 = sh4_r(14);
    (void)r0; (void)r2; (void)r5; (void)r6; (void)r7; (void)r14; (void)t;
    /* 8c07557c  mov.l @r4+,r7 */
    r7 = rd32(param_1);
    param_1 += 4u;
    /* 8c07557e  mov r14,r5 */
    r5 = r14;
    /* 8c075580  mov #8,r3 */
    /* 8c075582  mov.l r7,@r5 */
    sq_wr32(&sq, r5, r7);
    /* 8c075584  add #4,r5 */
    r5 = r14 + 4u;
    /* 8c075586  mov.l @r4+,r2 */
    r2 = rd32(param_1);
    param_1 += 4u;
    /* 8c075588  tst r3,r7 */
    t = (r7 & 0x8u) == 0;
    /* 8c07558a  mov.l r2,@r5 */
    sq_wr32(&sq, r5, r2);
    /* 8c07558c  mov.l @r4+,r6 */
    r6 = rd32(param_1);
    param_1 += 4u;
    /* 8c07558e  bt/s 0x8c0755a2; 8c075590  add #4,r5 */
    r5 += 4u;
    if (!t) {
        /* 8c075592  mov.l @r4,r4 */
        param_1 = rd32(param_1);
        /* 8c075594  mov #-64,r2 */
        /* 8c075596  and r2,r6 */
        r6 &= 0xffffffc0u;
        /* 8c075598  mov.l @r4+,r0 */
        r0 = rd32(param_1);
        param_1 += 4u;
        /* 8c07559a  or r0,r6 */
        r6 |= r0;
        /* 8c07559c  mov.l r6,@r5 */
        sq_wr32(&sq, r5, r6);
        /* 8c07559e  add #4,r5 */
        r5 += 4u;
        /* 8c0755a0  mov.l @r4,r6 */
        r6 = rd32(param_1);
    }
    /* 8c0755a2  mov.l r6,@r5 */
    sq_wr32(&sq, r5, r6);
    /* 8c0755a4  pref @r14 */
    sq_pref(&sq, r14);
    /* 8c0755a6  rts; 8c0755a8  add #32,r14 */
    r14 += 32u;
    sh4_set_r(4, param_1); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(14, r14);
    return;
}
