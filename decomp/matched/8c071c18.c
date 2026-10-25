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

void fn_8c071c18(u32 param_1, u32 param_2, u32 param_3, f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0, fl_ = 0;
    f32 fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    SqQueues sq;
    u32 sq_p = 0;
    sq_start(&sq, sh4_r(14));
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)pr; (void)fl_; (void)fr4;
    r15 -= 4u;
    wr32(r15, r13);
    r15 -= 4u;
    wr32(r15, r12);
    r15 -= 4u;
    wr32(r15, r11);
    r15 -= 4u;
    wr32(r15, r10);
    r15 -= 4u;
    wr32(r15, r9);
    r15 -= 4u;
    wr32(r15, r8);
    r15 -= 4u;
    wr32(r15, pr);
    r15 += 0xffffff68u;
    wr32(r15 + 24u, r4);
    r4 = 0x0u;
    wr32(r15 + 36u, r5);
    r4 >>= 1;
    wr32(r15 + 44u, r6);
    wr32(r15 + 28u, (rd32(0x8c0fc39cu) + 8u));
    wr32(r15 + 52u, 0x0u);
    r1 = r15 + 56u;
    wr32(r15 + 4u, r1);
    r1 += 32u;
    wr32(r15 + 12u, r1);
    r1 += 32u;
    wr32(r15 + 16u, r1);
    r1 = rd32(r15 + 24u);
    r5 = rd32(0x8c0fc390u);
    r1 = (((u32)(s32)(s16)rd16(r1) & 0xffffu) << 4) + r5;
    wr32(r15 + 8u, r1);
    if ((s32)rd32(r1 + 12u) < 0) {
        r4 |= 0x4u;
    }
    wr32(r15 + 40u, r4);
    r2 = rd32(r15 + 24u) + 4u;
    wr32(r15 + 24u, r2);
    r3 = ((u32)(s32)(s16)rd16(r2) & 0xffffu) << 4;
    r5 += r3;
    wr32(r15, r5);
    r5 = rd32(r5 + 12u);
    r4 = rd32(r15 + 40u) >> 1;
    if ((s32)r5 < 0) {
        r4 |= 0x4u;
    }
    wr32(r15 + 20u, r4);
    wr32(r15 + 32u, 0x1u);
    wr32(r15 + 36u, (rd32(r15 + 36u) + 8u));
    r3 = rd32(r15 + 44u);
    r3 -= 2u;
    for (;;) {
        t = (s32)r3 > 0;
        wr32(r15 + 44u, r3);
        if (!t) {
            fl_ = 1u;
            break;
        }
        wr32(r15 + 28u, (rd32(r15 + 28u) + 8u));
        wr32(r15 + 32u, (rd32(r15 + 32u) ^ 0x01u));
        wr32(r15 + 36u, (rd32(r15 + 36u) + 8u));
        r1 = rd32(r15 + 24u) + 4u;
        wr32(r15 + 24u, r1);
        r2 = rd32(r15);
        r10 = rd32(r15 + 8u);
        wr32(r15 + 8u, r2);
        r3 = ((u32)(s32)(s16)rd16(r1) & 0xffffu) << 2;
        r2 = rd32(0x8c0fc390u);
        r3 <<= 2;
        r3 += r2;
        wr32(r15, r3);
        r3 = rd32(r15 + 12u);
        r4 = rd32(r15 + 4u);
        wr32(r15 + 4u, r3);
        wr32(r15 + 12u, r4);
        r3 = (u32)((s32)rd32(r15 + 52u) >> 1);
        wr32(r15 + 52u, r3);
        r4 = rd32(r15 + 20u);
        r5 = rd32(rd32(r15) + 12u);
        r4 >>= 1;
        if ((s32)r5 < 0) {
            r4 |= 0x4u;
        }
        r5 = r4;
        wr32(r15 + 20u, r4);
        do {
            if (r5 != 0x7u) {
                if (rd32(r15 + 20u) == 0) {
                    r6 = rd32(r15 + 8u);
                    r7 = rd32(r15);
                    r2 = rd32(0x8c0fc3f0u);
                    r4 = rd32(r15 + 32u);
                    sh4_set_r(10, r10); sh4_set_r(12, r12);
                    sq_p = sh4_r(14);
                    a.r[0] = r4;
                    a.r[1] = r10;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r2, &a);
                    sq_moved(&sq, sq_p, sh4_r(14));
                    r10 = sh4_r(10); r12 = sh4_r(12);
                    if (r0 != 0) break;
                } else {
                    r6 = rd32(r15 + 8u);
                    r7 = rd32(r15);
                    r3 = rd32(0x8c0fc3f8u);
                    r4 = rd32(r15 + 32u);
                    sh4_set_r(10, r10); sh4_set_r(12, r12);
                    sq_p = sh4_r(14);
                    a.r[0] = r4;
                    a.r[1] = r10;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r3, &a);
                    sq_moved(&sq, sq_p, sh4_r(14));
                    r10 = sh4_r(10); r12 = sh4_r(12);
                    if (r0 != 0) break;
                }
                r0 = rd32(r15 + 52u);
                r9 = 0x8c055094u;
                r8 = 0x8c1127e4u;
                if ((r0 & 0x01u) == 0) {
                    r6 = rd32(r15 + 24u) - 8u;
                    r12 = rd32(r15 + 4u);
                    r0 = (u32)(s32)(s16)rd16(r6 + 2u);
                    r6 = rd32(0x8c0fc394u);
                    r4 = r12;
                    r0 = r0 & 0xffffu;
                    r5 = rd32(r15 + 36u);
                    r3 = r0;
                    r0 <<= 1;
                    r0 += r3;
                    r2 = rd32(r8);
                    r0 <<= 2;
                    r6 += r0;
                    r5 -= 16u;
                    r4 += 24u;
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(12, r12);
                    sq_p = sh4_r(14);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r2, &a);
                    sq_moved(&sq, sq_p, sh4_r(14));
                    r9 = sh4_r(9); r12 = sh4_r(12);
                    r13 = rd32(r15 + 28u) - 16u;
                    r4 = rd32(r13);
                    sh4_set_r(13, r13);
                    sq_p = sh4_r(14);
                    a.r[0] = r4;
                    a.r[1] = r12;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r9, &a);
                    sq_moved(&sq, sq_p, sh4_r(14));
                    r9 = sh4_r(9); r12 = sh4_r(12); r13 = sh4_r(13);
                    r5 = r12 + 12u;
                    r4 = rd32(r13 + 4u);
                    sq_p = sh4_r(14);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r9, &a);
                    sq_moved(&sq, sq_p, sh4_r(14));
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12);
                }
                if ((rd32(r15 + 52u) & 0x2u) == 0) {
                    r6 = rd32(r15 + 24u) - 4u;
                    r12 = rd32(r15 + 12u);
                    r0 = (u32)(s32)(s16)rd16(r6 + 2u);
                    r6 = rd32(0x8c0fc394u);
                    r4 = r12;
                    r0 = r0 & 0xffffu;
                    r5 = rd32(r15 + 36u);
                    r3 = r0;
                    r0 <<= 1;
                    r0 += r3;
                    r1 = rd32(r8);
                    r0 <<= 2;
                    r6 += r0;
                    r5 -= 8u;
                    r4 += 24u;
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(12, r12);
                    sq_p = sh4_r(14);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r1, &a);
                    sq_moved(&sq, sq_p, sh4_r(14));
                    r9 = sh4_r(9); r12 = sh4_r(12);
                    r13 = rd32(r15 + 28u) - 8u;
                    r4 = rd32(r13);
                    sh4_set_r(13, r13);
                    sq_p = sh4_r(14);
                    a.r[0] = r4;
                    a.r[1] = r12;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r9, &a);
                    sq_moved(&sq, sq_p, sh4_r(14));
                    r9 = sh4_r(9); r12 = sh4_r(12); r13 = sh4_r(13);
                    r5 = r12 + 12u;
                    r4 = rd32(r13 + 4u);
                    sq_p = sh4_r(14);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r9, &a);
                    sq_moved(&sq, sq_p, sh4_r(14));
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12);
                }
                wr32(r15 + 52u, 0x3u);
                r0 = rd32(r15 + 20u) & 0x3u;
                do {
                    if (r0 == 0x0u) {
                        r5 = rd32(r15 + 4u);
                        r4 = r10;
                        sh4_set_r(8, r8); sh4_set_r(9, r9);
                        sq_p = sh4_r(14);
                        a.r[0] = r10;
                        a.r[1] = r5;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = fr4;
                        r0 = tc_call(0x8c0757c8u, &a);
                        sq_moved(&sq, sq_p, sh4_r(14));
                        r5 = rd32(r15 + 12u);
                        r4 = rd32(r15 + 8u);
                        sq_p = sh4_r(14);
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = fr4;
                        r0 = tc_call(0x8c0757c8u, &a);
                        sq_moved(&sq, sq_p, sh4_r(14));
                        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12);
                        if (rd32(r15 + 20u) == 0) {
                            for (;;) {
                                r0 = (u32)(s32)(s16)rd16(rd32(r15 + 24u) + 2u);
                                r13 = rd32(r15 + 4u);
                                r0 = r0 & 0xffffu;
                                r6 = rd32(0x8c0fc394u);
                                r3 = r0;
                                r0 <<= 1;
                                r0 += r3;
                                r5 = rd32(r15 + 36u);
                                r2 = rd32(r8);
                                r0 <<= 2;
                                r4 = r13;
                                r6 += r0;
                                r4 += 24u;
                                sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                sq_p = sh4_r(14);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.r[2] = r6;
                                a.r[3] = r7;
                                a.fr[0] = fr4;
                                r0 = tc_call(r2, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r9 = sh4_r(9); r13 = sh4_r(13);
                                r4 = rd32(r15 + 28u);
                                r4 = rd32(r4);
                                sq_p = sh4_r(14);
                                a.r[0] = r4;
                                a.r[1] = r13;
                                a.r[2] = r6;
                                a.r[3] = r7;
                                a.fr[0] = fr4;
                                r0 = tc_call(r9, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r9 = sh4_r(9); r13 = sh4_r(13);
                                r4 = rd32(r15 + 28u);
                                r5 = r13 + 12u;
                                r4 = rd32(r4 + 4u);
                                sq_p = sh4_r(14);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.r[2] = r6;
                                a.r[3] = r7;
                                a.fr[0] = fr4;
                                r0 = tc_call(r9, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r13 = sh4_r(13);
                                r4 = rd32(r15);
                                sq_p = sh4_r(14);
                                a.r[0] = r4;
                                a.r[1] = r13;
                                a.r[2] = 0;
                                a.r[3] = 0;
                                a.fr[0] = fr4;
                                r0 = tc_call(0x8c0757c8u, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r14 = sh4_r(14);
                                r2 = rd32(r15 + 44u) - 1u;
                                t = r2 == 0;
                                wr32(r15 + 44u, r2);
                                if (t) {
                                    fl_ = 4u;
                                    break;
                                }
                                wr32(r15 + 28u, (rd32(r15 + 28u) + 8u));
                                wr32(r15 + 32u, (rd32(r15 + 32u) ^ 0x01u));
                                wr32(r15 + 36u, (rd32(r15 + 36u) + 8u));
                                r1 = rd32(r15 + 24u) + 4u;
                                wr32(r15 + 24u, r1);
                                r2 = rd32(r15);
                                r10 = rd32(r15 + 8u);
                                wr32(r15 + 8u, r2);
                                r3 = ((u32)(s32)(s16)rd16(r1) & 0xffffu) << 2;
                                r2 = rd32(0x8c0fc390u);
                                r3 <<= 2;
                                r3 += r2;
                                wr32(r15, r3);
                                r3 = rd32(r15 + 12u);
                                r4 = rd32(r15 + 4u);
                                wr32(r15 + 4u, r3);
                                wr32(r15 + 12u, r4);
                                r3 = rd32(r15);
                                r4 = rd32(r15 + 20u);
                                r5 = rd32(r3 + 12u);
                                r4 >>= 1;
                                if ((s32)r5 < 0) {
                                    r4 |= 0x4u;
                                }
                                r5 = r4;
                                t = r5 == 0;
                                wr32(r15 + 20u, r5);
                                if (!t) {
                                    fl_ = 3u;
                                    break;
                                }
                                r6 = rd32(r15 + 8u);
                                r7 = rd32(r15);
                                r2 = rd32(0x8c0fc3f0u);
                                r4 = rd32(r15 + 32u);
                                sh4_set_r(10, r10);
                                sq_p = sh4_r(14);
                                a.r[0] = r4;
                                a.r[1] = r10;
                                a.r[2] = r6;
                                a.r[3] = r7;
                                a.fr[0] = fr4;
                                r0 = tc_call(r2, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r8 = sh4_r(8); r10 = sh4_r(10); r12 = sh4_r(12); r14 = sh4_r(14);
                                if (r0 != 0) {
                                    fl_ = 2u;
                                    break;
                                }
                            }
                            do {
                                if (fl_ == 4u) {
                                    fl_ = 0u;
                                    fl_ = 5u;
                                    break;
                                }
                                if (fl_ == 3u) {
                                    fl_ = 0u;
                                } else if (fl_ == 2u) {
                                    fl_ = 0u;
                                    break;
                                }
                                r6 = rd32(r15 + 8u);
                                r7 = rd32(r15);
                                r3 = rd32(0x8c0fc3f8u);
                                r4 = rd32(r15 + 32u);
                                sh4_set_r(10, r10);
                                sq_p = sh4_r(14);
                                a.r[0] = r4;
                                a.r[1] = r10;
                                a.r[2] = r6;
                                a.r[3] = r7;
                                a.fr[0] = fr4;
                                r0 = tc_call(r3, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12); r14 = sh4_r(14);
                                if (r0 == 0) {
                                    fl_ = 6u;
                                    break;
                                }
                                fl_ = 7u;
                                break;
                            } while (0);
                            if (fl_ == 7u) {
                                fl_ = 0u;
                                break;
                            }
                            if (fl_ != 6u) {
                                if (fl_ == 5u) break;
                                r3 = 0xf0000000u;
                                r4 = r14 - 64u;
                                sq_wr32(&sq, r4, r3);
                                fl_ = 8u;
                                break;
                            }
                            fl_ = 0u;
                        }
                    } else if (r0 != 0x1u) {
                        if (r0 == 0x2u) {
                            r5 = rd32(r15 + 4u);
                            r4 = r10;
                            sh4_set_r(8, r8); sh4_set_r(9, r9);
                            sq_p = sh4_r(14);
                            a.r[0] = r10;
                            a.r[1] = r5;
                            a.r[2] = 0;
                            a.r[3] = 0;
                            a.fr[0] = fr4;
                            r0 = tc_call(0x8c0757c8u, &a);
                            sq_moved(&sq, sq_p, sh4_r(14));
                            r10 = sh4_r(10);
                            r5 = rd32(r15 + 12u);
                            r7 = rd32(r15 + 4u);
                            r4 = rd32(r15 + 8u);
                            sq_p = sh4_r(14);
                            a.r[0] = r4;
                            a.r[1] = r5;
                            a.r[2] = r10;
                            a.r[3] = r7;
                            a.fr[0] = 0;
                            r0 = tc_call(0x8c071b88u, &a);
                            sq_moved(&sq, sq_p, sh4_r(14));
                            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12);
                        }
                    } else {
                        r5 = rd32(r15 + 4u);
                        r6 = rd32(r15 + 8u);
                        r7 = rd32(r15 + 12u);
                        r4 = r10;
                        sh4_set_r(8, r8); sh4_set_r(9, r9);
                        sq_p = sh4_r(14);
                        a.r[0] = r10;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = r7;
                        a.fr[0] = 0;
                        r0 = tc_call(0x8c071b88u, &a);
                        sq_moved(&sq, sq_p, sh4_r(14));
                        r5 = rd32(r15 + 12u);
                        r4 = rd32(r15 + 8u);
                        sq_p = sh4_r(14);
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = fr4;
                        r0 = tc_call(0x8c0757c8u, &a);
                        sq_moved(&sq, sq_p, sh4_r(14));
                        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12);
                    }
                    for (;;) {
                        wr32(r15 + 40u, 0x1u);
                        r6 = rd32(r15 + 24u);
                        r13 = rd32(r15 + 16u);
                        r0 = (u32)(s32)(s16)rd16(r6 + 2u);
                        r6 = rd32(0x8c0fc394u);
                        r4 = r13;
                        r0 = r0 & 0xffffu;
                        r3 = rd32(r8);
                        r2 = r0;
                        r0 <<= 1;
                        r0 += r2;
                        r5 = rd32(r15 + 36u);
                        r11 = rd32(r15 + 20u);
                        r0 <<= 2;
                        r6 += r0;
                        r4 += 24u;
                        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        sq_p = sh4_r(14);
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = r7;
                        a.fr[0] = fr4;
                        r0 = tc_call(r3, &a);
                        sq_moved(&sq, sq_p, sh4_r(14));
                        r9 = sh4_r(9); r13 = sh4_r(13);
                        r4 = rd32(r15 + 28u);
                        r4 = rd32(r4);
                        sq_p = sh4_r(14);
                        a.r[0] = r4;
                        a.r[1] = r13;
                        a.r[2] = r6;
                        a.r[3] = r7;
                        a.fr[0] = fr4;
                        r0 = tc_call(r9, &a);
                        sq_moved(&sq, sq_p, sh4_r(14));
                        r9 = sh4_r(9); r13 = sh4_r(13);
                        r4 = rd32(r15 + 28u);
                        r5 = r13 + 12u;
                        r4 = rd32(r4 + 4u);
                        sq_p = sh4_r(14);
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = r7;
                        a.fr[0] = fr4;
                        r0 = tc_call(r9, &a);
                        sq_moved(&sq, sq_p, sh4_r(14));
                        r10 = sh4_r(10); r11 = sh4_r(11);
                        r4 = rd32(r15 + 44u);
                        r4 -= 1u; t = r4 == 0;
                        if (!t) {
                            wr32(r15 + 48u, ((((u32)(s32)(s16)rd16((rd32(r15 + 24u) + 4u)) & 0xffffu) << 4) + rd32(0x8c0fc390u)));
                            r5 = rd32(r15 + 48u);
                            r4 = rd32(r15 + 20u);
                            r5 = rd32(r5 + 12u);
                            r4 >>= 1;
                            if ((s32)r5 < 0) {
                                r4 |= 0x4u;
                            }
                            r5 = r4;
                            wr32(r15 + 20u, r4);
                            if (r5 != 0x7u) {
                                r0 = rd32(r15 + 32u);
                                r3 = rd32(r15 + 20u);
                                r0 ^= 0x01u;
                                t = r3 == 0;
                                r4 = r0;
                                if (t) {
                                    r6 = rd32(r15);
                                    r7 = rd32(r15 + 48u);
                                    r1 = rd32(0x8c0fc3f0u);
                                    r5 = rd32(r15 + 8u);
                                    sq_p = sh4_r(14);
                                    a.r[0] = r4;
                                    a.r[1] = r5;
                                    a.r[2] = r6;
                                    a.r[3] = r7;
                                    a.fr[0] = fr4;
                                    r0 = tc_call(r1, &a);
                                    sq_moved(&sq, sq_p, sh4_r(14));
                                    r10 = sh4_r(10); r11 = sh4_r(11);
                                    if (r0 == 0) {
                                        wr32(r15 + 40u, 0x0u);
                                    }
                                } else {
                                    r6 = rd32(r15);
                                    r7 = rd32(r15 + 48u);
                                    r3 = rd32(0x8c0fc3f8u);
                                    r5 = rd32(r15 + 8u);
                                    sq_p = sh4_r(14);
                                    a.r[0] = r4;
                                    a.r[1] = r5;
                                    a.r[2] = r6;
                                    a.r[3] = r7;
                                    a.fr[0] = fr4;
                                    r0 = tc_call(r3, &a);
                                    sq_moved(&sq, sq_p, sh4_r(14));
                                    r10 = sh4_r(10); r11 = sh4_r(11);
                                    if (r0 == 0) {
                                        r2 = 0x0u;
                                        wr32(r15 + 40u, r2);
                                    }
                                }
                            }
                        }
                        r13 = 0x8c075850u;
                        r12 = rd32(r15 + 40u);
                        r0 = r11;
                        do {
                            if (r11 == 0x2u) {
                                r5 = rd32(r15 + 16u);
                                r4 = rd32(r15);
                                sh4_set_r(12, r12); sh4_set_r(13, r13);
                                sq_p = sh4_r(14);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.r[2] = 0;
                                a.r[3] = 0;
                                a.fr[0] = fr4;
                                r0 = tc_call(0x8c0757c8u, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r5 = rd32(r15 + 12u);
                                r6 = rd32(r15);
                                r7 = rd32(r15 + 16u);
                                r4 = rd32(r15 + 8u);
                                sq_p = sh4_r(14);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.r[2] = r6;
                                a.r[3] = r7;
                                a.fr[0] = 0;
                                r0 = tc_call(0x8c071b88u, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r8 = sh4_r(8); r9 = sh4_r(9); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
                                if (rd32(r15 + 40u) == 0) {
                                    sq_p = sh4_r(14);
                                    a.r[0] = r4;
                                    a.r[1] = r5;
                                    a.r[2] = r6;
                                    a.r[3] = r7;
                                    a.fr[0] = fr4;
                                    r0 = tc_call(r13, &a);
                                    sq_moved(&sq, sq_p, sh4_r(14));
                                    r8 = sh4_r(8); r9 = sh4_r(9); r12 = sh4_r(12); r14 = sh4_r(14);
                                }
                            } else if (r0 == 0x3u) {
                                r13 = rd32(r15);
                                r11 = rd32(r15 + 16u);
                                r5 = rd32(r15 + 4u);
                                r4 = r10;
                                sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                sq_p = sh4_r(14);
                                a.r[0] = r10;
                                a.r[1] = r5;
                                a.r[2] = r13;
                                a.r[3] = r11;
                                a.fr[0] = 0;
                                r0 = tc_call(0x8c071b88u, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r11 = sh4_r(11); r13 = sh4_r(13);
                                r5 = rd32(r15 + 12u);
                                r7 = r11;
                                r4 = rd32(r15 + 8u);
                                sq_p = sh4_r(14);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.r[2] = r13;
                                a.r[3] = r11;
                                a.fr[0] = 0;
                                r0 = tc_call(0x8c071b88u, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r11 = sh4_r(11); r13 = sh4_r(13);
                                r4 = r13;
                                sq_p = sh4_r(14);
                                a.r[0] = r13;
                                a.r[1] = r11;
                                a.r[2] = 0;
                                a.r[3] = 0;
                                a.fr[0] = fr4;
                                r0 = tc_call(0x8c0757c8u, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r8 = sh4_r(8); r9 = sh4_r(9); r12 = sh4_r(12); r14 = sh4_r(14);
                            } else {
                                if (r0 == 0x4u) {
                                    r5 = rd32(r15 + 16u);
                                    r6 = r10;
                                    r7 = rd32(r15 + 4u);
                                    r4 = rd32(r15);
                                    sh4_set_r(12, r12); sh4_set_r(13, r13);
                                    sq_p = sh4_r(14);
                                    a.r[0] = r4;
                                    a.r[1] = r5;
                                    a.r[2] = r10;
                                    a.r[3] = r7;
                                    a.fr[0] = 0;
                                    r0 = tc_call(0x8c071b88u, &a);
                                    sq_moved(&sq, sq_p, sh4_r(14));
                                    r12 = sh4_r(12); r13 = sh4_r(13);
                                    if (rd32(r15 + 40u) == 0) {
                                        sq_p = sh4_r(14);
                                        a.r[0] = r4;
                                        a.r[1] = r5;
                                        a.r[2] = r6;
                                        a.r[3] = r7;
                                        a.fr[0] = fr4;
                                        r0 = tc_call(r13, &a);
                                        sq_moved(&sq, sq_p, sh4_r(14));
                                        r12 = sh4_r(12); r13 = sh4_r(13);
                                    }
                                } else if (r0 != 0x5u) {
                                    if (r0 == 0x6u) {
                                        r5 = rd32(r15 + 16u);
                                        r7 = rd32(r15 + 4u);
                                        r4 = rd32(r15);
                                        sh4_set_r(12, r12); sh4_set_r(13, r13);
                                        sq_p = sh4_r(14);
                                        a.r[0] = r4;
                                        a.r[1] = r5;
                                        a.r[2] = r10;
                                        a.r[3] = r7;
                                        a.fr[0] = 0;
                                        r0 = tc_call(0x8c071b88u, &a);
                                        sq_moved(&sq, sq_p, sh4_r(14));
                                        r8 = sh4_r(8); r9 = sh4_r(9); r14 = sh4_r(14);
                                        r12 = 0x1u;
                                        break;
                                    }
                                    r5 = rd32(r15 + 4u);
                                    r6 = rd32(r15);
                                    r7 = rd32(r15 + 16u);
                                    r4 = r10;
                                    sh4_set_r(12, r12); sh4_set_r(13, r13);
                                    sq_p = sh4_r(14);
                                    a.r[0] = r10;
                                    a.r[1] = r5;
                                    a.r[2] = r6;
                                    a.r[3] = r7;
                                    a.fr[0] = 0;
                                    r0 = tc_call(0x8c071b88u, &a);
                                    sq_moved(&sq, sq_p, sh4_r(14));
                                    r13 = sh4_r(13);
                                    if (rd32(r15 + 40u) == 0) {
                                        sq_p = sh4_r(14);
                                        a.r[0] = r4;
                                        a.r[1] = r5;
                                        a.r[2] = r6;
                                        a.r[3] = r7;
                                        a.fr[0] = fr4;
                                        r0 = tc_call(r13, &a);
                                        sq_moved(&sq, sq_p, sh4_r(14));
                                    }
                                    r5 = rd32(r15 + 16u);
                                    r4 = rd32(r15);
                                    sq_p = sh4_r(14);
                                    a.r[0] = r4;
                                    a.r[1] = r5;
                                    a.r[2] = 0;
                                    a.r[3] = 0;
                                    a.fr[0] = fr4;
                                    r0 = tc_call(0x8c0757c8u, &a);
                                    sq_moved(&sq, sq_p, sh4_r(14));
                                    r8 = sh4_r(8); r9 = sh4_r(9); r12 = sh4_r(12); r14 = sh4_r(14);
                                    break;
                                }
                                r5 = rd32(r15 + 16u);
                                r6 = rd32(r15 + 8u);
                                r7 = rd32(r15 + 12u);
                                r4 = rd32(r15);
                                sh4_set_r(12, r12); sh4_set_r(13, r13);
                                sq_p = sh4_r(14);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.r[2] = r6;
                                a.r[3] = r7;
                                a.fr[0] = 0;
                                r0 = tc_call(0x8c071b88u, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r8 = sh4_r(8); r9 = sh4_r(9); r12 = sh4_r(12); r14 = sh4_r(14);
                            }
                        } while (0);
                        r3 = rd32(r15 + 44u) - 1u;
                        t = r3 == 0;
                        wr32(r15 + 44u, r3);
                        if (t) {
                            fl_ = 12u;
                            break;
                        }
                        r2 = rd32(r15 + 28u);
                        t = r12 == 0;
                        r2 += 8u;
                        wr32(r15 + 28u, r2);
                        wr32(r15 + 32u, (rd32(r15 + 32u) ^ 0x01u));
                        wr32(r15 + 36u, (rd32(r15 + 36u) + 8u));
                        wr32(r15 + 24u, (rd32(r15 + 24u) + 4u));
                        r2 = rd32(r15);
                        r10 = rd32(r15 + 8u);
                        wr32(r15 + 8u, r2);
                        wr32(r15, rd32(r15 + 48u));
                        r2 = rd32(r15 + 12u);
                        r4 = rd32(r15 + 4u);
                        wr32(r15 + 4u, r2);
                        wr32(r15 + 12u, rd32(r15 + 16u));
                        wr32(r15 + 16u, r4);
                        if (t) {
                            if (rd32(r15 + 20u) == 0) {
                                for (;;) {
                                    r0 = (u32)(s32)(s16)rd16(rd32(r15 + 24u) + 2u);
                                    r13 = rd32(r15 + 4u);
                                    r0 = r0 & 0xffffu;
                                    r6 = rd32(0x8c0fc394u);
                                    r3 = r0;
                                    r0 <<= 1;
                                    r0 += r3;
                                    r5 = rd32(r15 + 36u);
                                    r2 = rd32(r8);
                                    r0 <<= 2;
                                    r4 = r13;
                                    r6 += r0;
                                    r4 += 24u;
                                    sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                    sq_p = sh4_r(14);
                                    a.r[0] = r4;
                                    a.r[1] = r5;
                                    a.r[2] = r6;
                                    a.r[3] = r7;
                                    a.fr[0] = fr4;
                                    r0 = tc_call(r2, &a);
                                    sq_moved(&sq, sq_p, sh4_r(14));
                                    r9 = sh4_r(9); r13 = sh4_r(13);
                                    r4 = rd32(r15 + 28u);
                                    r4 = rd32(r4);
                                    sq_p = sh4_r(14);
                                    a.r[0] = r4;
                                    a.r[1] = r13;
                                    a.r[2] = r6;
                                    a.r[3] = r7;
                                    a.fr[0] = fr4;
                                    r0 = tc_call(r9, &a);
                                    sq_moved(&sq, sq_p, sh4_r(14));
                                    r9 = sh4_r(9); r13 = sh4_r(13);
                                    r4 = rd32(r15 + 28u);
                                    r5 = r13 + 12u;
                                    r4 = rd32(r4 + 4u);
                                    sq_p = sh4_r(14);
                                    a.r[0] = r4;
                                    a.r[1] = r5;
                                    a.r[2] = r6;
                                    a.r[3] = r7;
                                    a.fr[0] = fr4;
                                    r0 = tc_call(r9, &a);
                                    sq_moved(&sq, sq_p, sh4_r(14));
                                    r13 = sh4_r(13);
                                    r4 = rd32(r15);
                                    sq_p = sh4_r(14);
                                    a.r[0] = r4;
                                    a.r[1] = r13;
                                    a.r[2] = 0;
                                    a.r[3] = 0;
                                    a.fr[0] = fr4;
                                    r0 = tc_call(0x8c0757c8u, &a);
                                    sq_moved(&sq, sq_p, sh4_r(14));
                                    r14 = sh4_r(14);
                                    r2 = rd32(r15 + 44u) - 1u;
                                    t = r2 == 0;
                                    wr32(r15 + 44u, r2);
                                    if (t) {
                                        fl_ = 11u;
                                        break;
                                    }
                                    wr32(r15 + 28u, (rd32(r15 + 28u) + 8u));
                                    wr32(r15 + 32u, (rd32(r15 + 32u) ^ 0x01u));
                                    wr32(r15 + 36u, (rd32(r15 + 36u) + 8u));
                                    r1 = rd32(r15 + 24u) + 4u;
                                    wr32(r15 + 24u, r1);
                                    r2 = rd32(r15);
                                    r10 = rd32(r15 + 8u);
                                    wr32(r15 + 8u, r2);
                                    r3 = ((u32)(s32)(s16)rd16(r1) & 0xffffu) << 2;
                                    r2 = rd32(0x8c0fc390u);
                                    r3 <<= 2;
                                    r3 += r2;
                                    wr32(r15, r3);
                                    r3 = rd32(r15 + 12u);
                                    r4 = rd32(r15 + 4u);
                                    wr32(r15 + 4u, r3);
                                    wr32(r15 + 12u, r4);
                                    r3 = rd32(r15);
                                    r4 = rd32(r15 + 20u);
                                    r5 = rd32(r3 + 12u);
                                    r4 >>= 1;
                                    if ((s32)r5 < 0) {
                                        r4 |= 0x4u;
                                    }
                                    r5 = r4;
                                    t = r5 == 0;
                                    wr32(r15 + 20u, r5);
                                    if (!t) {
                                        fl_ = 10u;
                                        break;
                                    }
                                    r6 = rd32(r15 + 8u);
                                    r7 = rd32(r15);
                                    r2 = rd32(0x8c0fc3f0u);
                                    r4 = rd32(r15 + 32u);
                                    sh4_set_r(10, r10);
                                    sq_p = sh4_r(14);
                                    a.r[0] = r4;
                                    a.r[1] = r10;
                                    a.r[2] = r6;
                                    a.r[3] = r7;
                                    a.fr[0] = fr4;
                                    r0 = tc_call(r2, &a);
                                    sq_moved(&sq, sq_p, sh4_r(14));
                                    r8 = sh4_r(8); r10 = sh4_r(10); r12 = sh4_r(12); r14 = sh4_r(14);
                                    if (r0 != 0) {
                                        fl_ = 9u;
                                        break;
                                    }
                                }
                                if (fl_ == 11u) {
                                    fl_ = 0u;
                                    fl_ = 12u;
                                    break;
                                }
                                if (fl_ == 10u) {
                                    fl_ = 0u;
                                } else if (fl_ == 9u) {
                                    fl_ = 0u;
                                    fl_ = 13u;
                                    break;
                                }
                                r6 = rd32(r15 + 8u);
                                r7 = rd32(r15);
                                r3 = rd32(0x8c0fc3f8u);
                                r4 = rd32(r15 + 32u);
                                sh4_set_r(10, r10);
                                sq_p = sh4_r(14);
                                a.r[0] = r4;
                                a.r[1] = r10;
                                a.r[2] = r6;
                                a.r[3] = r7;
                                a.fr[0] = fr4;
                                r0 = tc_call(r3, &a);
                                sq_moved(&sq, sq_p, sh4_r(14));
                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12); r14 = sh4_r(14);
                                if (r0 != 0) {
                                    fl_ = 14u;
                                    break;
                                }
                            }
                        } else {
                            r0 = 0xf0000000u;
                            r4 = r14 - 64u;
                            sq_wr32(&sq, r4, r0);
                            sq_pref(&sq, r4);
                            if (rd32(r15 + 40u) != 0) {
                                fl_ = 15u;
                                break;
                            }
                            if (rd32(r15 + 20u) == 0x7u) {
                                fl_ = 15u;
                                break;
                            }
                        }
                    }
                    if (fl_ == 15u) {
                        fl_ = 0u;
                        fl_ = 16u;
                        break;
                    }
                    if (fl_ != 14u) {
                        if (fl_ == 13u) {
                            fl_ = 0u;
                        } else if (fl_ == 12u) {
                            fl_ = 0u;
                            fl_ = 17u;
                            break;
                        }
                        r3 = 0xf0000000u;
                        r4 = r14 - 64u;
                        sq_wr32(&sq, r4, r3);
                        fl_ = 8u;
                        break;
                    }
                    fl_ = 0u;
                } while (0);
                if (fl_ == 17u) {
                    fl_ = 0u;
                    fl_ = 5u;
                    break;
                }
                if (fl_ == 16u) {
                    fl_ = 0u;
                } else {
                    if (fl_ == 8u) {
                        fl_ = 0u;
                    } else {
                        if (fl_ == 5u) break;
                        r2 = 0xf0000000u;
                        r4 = r14 - 64u;
                        sq_wr32(&sq, r4, r2);
                    }
                    sq_pref(&sq, r4);
                }
            }
        } while (0);
        if (fl_ == 5u) {
            fl_ = 0u;
            fl_ = 18u;
            break;
        }
        r3 = rd32(r15 + 44u) - 1u;
    }
    do {
        if (fl_ == 18u) {
            fl_ = 0u;
        } else if (fl_ == 1u) {
            fl_ = 0u;
            break;
        }
        r1 = 0xf0000000u;
        r4 = r14 - 64u;
        sq_wr32(&sq, r4, r1);
        sq_pref(&sq, r4);
    } while (0);
    r1 = rd32(r15 + 28u);
    r3 = 0x8c0fc39cu;
    r1 += 8u;
    sq_wr32(&sq, r3, r1);
    r15 += 0x98u;
    pr = rd32(r15); r15 += 4u;
    r8 = rd32(r15);
    r15 += 4u;
    r9 = rd32(r15);
    r15 += 4u;
    r10 = rd32(r15);
    r15 += 4u;
    r11 = rd32(r15);
    r15 += 4u;
    r12 = rd32(r15);
    r15 += 4u;
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
