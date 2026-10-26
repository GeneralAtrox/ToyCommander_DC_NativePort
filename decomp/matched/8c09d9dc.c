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

void fn_8c09d9dc(u32 param_1, s32 param_2)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0;
    f32 fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    SqQueues sq;
    sq_start(&sq, sh4_r(14));
    r6 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c09d9dc  mov.l @(4,r4),r7 */
    r7 = rd32(param_1 + 4u);
    /* 8c09d9de  mov.b @(2,r7),r0 */
    /* 8c09d9e0  extu.b r0,r5 */
    r5 = (u32)(s32)(s8)rd8(r7 + 2u) & 0xffu;
    /* 8c09d9e2  mov.w @r7,r0 */
    r0 = (u32)(s32)(s16)rd16(r7);
    /* 8c09d9e4  mov.l @(8,r4),r3 */
    r3 = rd32(param_1 + 8u);
    /* 8c09d9e6  shar r0 */
    t = r0 & 1u;
    /* 8c09d9e8  bf/s 0x8c09d9f2; 8c09d9ea  mov #0,r0 */
    r0 = 0x0u;
    if (t) {
        /* 8c09d9ec  mov.l @(4,r7),r2 */
        /* 8c09d9ee  mov r14,r13 */
        /* 8c09d9f0  add r2,r13 */
        r13 = r14 + rd32(r7 + 4u);
    }
    do {
        /* 8c09d9f2  extu.b r0,r1 */
        r1 = r0 & 0xffu;
        /* 8c09d9f4  mov.w @(8,r7),r0 */
        r0 = (u32)(s32)(s16)rd16(r7 + 8u);
        /* 8c09d9f6  add #8,r7 */
        /* 8c09d9f8  add r1,r5 */
        r5 += r1;
        /* 8c09d9fa  shar r0 */
        t = r0 & 1u; r0 = (u32)((s32)r0 >> 1);
        /* 8c09d9fc  bt/s 0x8c09da06; 8c09d9fe  mov.l @(r0,r3),r2 */
        r2 = rd32(r0 + r3);
        r7 += 8u;
        if (t) break;
        /* 8c09da00  cmp/eq r2,r6 */
        t = r6 == r2;
        /* 8c09da02  bt/s 0x8c09d9f2; 8c09da04  mov.b @(2,r7),r0 */
        r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    } while (t);
    /* 8c09da06  mov.l r7,@(4,r4) */
    sq_wr32(&sq, param_1 + 4u, r7);
    /* 8c09da08  mov.l r2,@(16,r4) */
    sq_wr32(&sq, param_1 + 16u, r2);
    /* 8c09da0a  mov.l @(0x8c09db98),r7 */
    r7 = 0x00ff00ffu;
    /* 8c09da0c  add #-8,r15 */
    r15 -= 8u;
    /* 8c09da0e  shar r5 */
    r5 = (u32)((s32)r5 >> 1);
    for (;;) {
        /* 8c09da10  mov.b @r10,r6 */
        r6 = (u32)(s32)(s8)rd8(r10);
        /* 8c09da12  pref @r14 */
        sq_pref(&sq, r14);
        /* 8c09da14  mov.b @r10+,r0 */
        r0 = (u32)(s32)(s8)rd8(r10);
        r10 += 1u;
        /* 8c09da16  shar r6 */
        r6 = (u32)((s32)r6 >> 1);
        /* 8c09da18  tst #0x01,r0 */
        t = (r0 & 0x01u) == 0;
        /* 8c09da1a  bt/s 0x8c09da28; 8c09da1c  exts.b r6,r0 */
        r0 = (u32)(s32)(s8)r6;
        if (!t) {
            /* 8c09da1e  mov.b @r9+,r10 */
            r10 = (u32)(s32)(s8)rd8(r9);
            /* 8c09da20  mov.l @r4,r3 */
            r3 = rd32(param_1);
            /* 8c09da22  shll2 r10 */
            r10 <<= 3;
            /* 8c09da24  shll r10 */
            /* 8c09da26  add r3,r10 */
            r10 += r3;
            r9 += 1u;
        }
        /* 8c09da28  mov.b @r10,r6 */
        r6 = (u32)(s32)(s8)rd8(r10);
        /* 8c09da2a  add #-128,r0 */
        r0 -= 128u;
        /* 8c09da2c  shll2 r0 */
        r0 <<= 2;
        /* 8c09da2e  shar r6 */
        r6 = (u32)((s32)r6 >> 1);
        /* 8c09da30  mov.l @(r0,r8),r3 */
        r3 = rd32(r0 + r8);
        /* 8c09da32  add r3,r12 */
        r12 += r3;
        /* 8c09da34  mov.b @r10+,r0 */
        r0 = (u32)(s32)(s8)rd8(r10);
        r10 += 1u;
        /* 8c09da36  tst #0x01,r0 */
        t = (r0 & 0x01u) == 0;
        /* 8c09da38  bt/s 0x8c09da46; 8c09da3a  exts.b r6,r0 */
        r0 = (u32)(s32)(s8)r6;
        if (!t) {
            /* 8c09da3c  mov.b @r9+,r10 */
            r10 = (u32)(s32)(s8)rd8(r9);
            /* 8c09da3e  shll2 r10 */
            r10 <<= 2;
            /* 8c09da40  mov.l @r4,r3 */
            r3 = rd32(param_1);
            /* 8c09da42  shll r10 */
            r10 <<= 1;
            /* 8c09da44  add r3,r10 */
            r10 += r3;
            r9 += 1u;
        }
        /* 8c09da46  add #-128,r0 */
        r0 -= 128u;
        /* 8c09da48  mov.b @r10,r6 */
        r6 = (u32)(s32)(s8)rd8(r10);
        /* 8c09da4a  shll2 r0 */
        r0 <<= 2;
        /* 8c09da4c  mov.l @(r0,r8),r3 */
        r3 = rd32(r0 + r8);
        /* 8c09da4e  shar r6 */
        r6 = (u32)((s32)r6 >> 1);
        /* 8c09da50  mov.b @r10+,r0 */
        r0 = (u32)(s32)(s8)rd8(r10);
        r10 += 1u;
        /* 8c09da52  shll16 r3 */
        r3 <<= 16;
        /* 8c09da54  add r3,r12 */
        r12 += r3;
        /* 8c09da56  tst #0x01,r0 */
        t = (r0 & 0x01u) == 0;
        /* 8c09da58  bt/s 0x8c09da66; 8c09da5a  exts.b r6,r0 */
        r0 = (u32)(s32)(s8)r6;
        if (!t) {
            /* 8c09da5c  mov.b @r9+,r10 */
            r10 = (u32)(s32)(s8)rd8(r9);
            /* 8c09da5e  shll2 r10 */
            r10 <<= 2;
            /* 8c09da60  mov.l @r4,r3 */
            r3 = rd32(param_1);
            /* 8c09da62  shll r10 */
            r10 <<= 1;
            /* 8c09da64  add r3,r10 */
            r10 += r3;
            r9 += 1u;
        }
        /* 8c09da66  shll2 r0 */
        r0 <<= 2;
        /* 8c09da68  mov.l @r13+,r6 */
        r6 = rd32(r13);
        r13 += 4u;
        /* 8c09da6a  mov.l @(r0,r8),r3 */
        r3 = rd32(r0 + r8);
        /* 8c09da6c  add r3,r11 */
        r11 += r3;
        /* 8c09da6e  mov.b @r10,r3 */
        /* 8c09da70  shar r3 */
        r3 = (u32)((s32)(u32)(s32)(s8)rd8(r10) >> 1);
        /* 8c09da72  mov.b r3,@r15 */
        wr8(r15, (u8)r3);
        /* 8c09da74  mov.b @r10+,r0 */
        r0 = (u32)(s32)(s8)rd8(r10);
        r10 += 1u;
        /* 8c09da76  tst #0x01,r0 */
        t = (r0 & 0x01u) == 0;
        /* 8c09da78  bt/s 0x8c09da86; 8c09da7a  add r11,r6 */
        r6 += r11;
        if (!t) {
            /* 8c09da7c  mov.b @r9+,r10 */
            r10 = (u32)(s32)(s8)rd8(r9);
            /* 8c09da7e  shll2 r10 */
            r10 <<= 2;
            /* 8c09da80  mov.l @r4,r3 */
            r3 = rd32(param_1);
            /* 8c09da82  shll r10 */
            r10 <<= 1;
            /* 8c09da84  add r3,r10 */
            r10 += r3;
            r9 += 1u;
        }
        /* 8c09da86  mov.b @r15,r0 */
        /* 8c09da88  shll2 r0 */
        /* 8c09da8a  mov.l @(r0,r8),r3 */
        r3 = rd32(((u32)(s32)(s8)rd8(r15) << 2) + r8);
        /* 8c09da8c  mov.l r3,@(4,r15) */
        wr32(r15 + 4u, r3);
        /* 8c09da8e  add r3,r11 */
        r11 += r3;
        /* 8c09da90  shll16 r3 */
        r3 <<= 16;
        /* 8c09da92  add r12,r3 */
        r3 += r12;
        /* 8c09da94  add r3,r6 */
        r6 += r3;
        /* 8c09da96  mov.l r6,@r14 */
        sq_wr32(&sq, r14, r6);
        /* 8c09da98  mov.l @(0x8c09db9c),r3 */
        /* 8c09da9a  and r7,r6 */
        r6 &= r7;
        /* 8c09da9c  mov.l @r13+,r2 */
        r2 = rd32(r13);
        /* 8c09da9e  and r3,r2 */
        r2 &= 0xff00ff00u;
        /* 8c09daa0  mov.b @r10,r1 */
        r1 = (u32)(s32)(s8)rd8(r10);
        /* 8c09daa2  add r2,r6 */
        r6 += r2;
        /* 8c09daa4  shar r1 */
        r1 = (u32)((s32)r1 >> 1);
        /* 8c09daa6  mov.b r1,@r15 */
        wr8(r15, (u8)r1);
        /* 8c09daa8  mov.b @r10+,r0 */
        r0 = (u32)(s32)(s8)rd8(r10);
        r10 += 1u;
        r13 += 4u;
        /* 8c09daaa  tst #0x01,r0 */
        /* 8c09daac  bt 0x8c09dab8 */
        if ((r0 & 0x01u) != 0) {
            /* 8c09daae  mov.b @r9+,r10 */
            r10 = (u32)(s32)(s8)rd8(r9);
            /* 8c09dab0  mov.l @r4,r2 */
            r2 = rd32(param_1);
            /* 8c09dab2  shll2 r10 */
            r10 <<= 3;
            /* 8c09dab4  shll r10 */
            /* 8c09dab6  add r2,r10 */
            r10 += r2;
            r9 += 1u;
        }
        /* 8c09dab8  mov.b @r15,r0 */
        /* 8c09daba  shll2 r0 */
        /* 8c09dabc  mov.l @(r0,r8),r3 */
        r3 = rd32(((u32)(s32)(s8)rd8(r15) << 2) + r8);
        /* 8c09dabe  add r3,r11 */
        r11 += r3;
        /* 8c09dac0  mov.b @r10,r2 */
        /* 8c09dac2  shar r2 */
        r2 = (u32)((s32)(u32)(s32)(s8)rd8(r10) >> 1);
        /* 8c09dac4  mov.b r2,@r15 */
        wr8(r15, (u8)r2);
        /* 8c09dac6  mov.b @r10+,r0 */
        r0 = (u32)(s32)(s8)rd8(r10);
        r10 += 1u;
        /* 8c09dac8  tst #0x01,r0 */
        t = (r0 & 0x01u) == 0;
        /* 8c09daca  bt/s 0x8c09dad8; 8c09dacc  add r11,r6 */
        r6 += r11;
        if (!t) {
            /* 8c09dace  mov.b @r9+,r10 */
            r10 = (u32)(s32)(s8)rd8(r9);
            /* 8c09dad0  mov.l @r4,r3 */
            r3 = rd32(param_1);
            /* 8c09dad2  shll2 r10 */
            r10 <<= 3;
            /* 8c09dad4  shll r10 */
            /* 8c09dad6  add r3,r10 */
            r10 += r3;
            r9 += 1u;
        }
        /* 8c09dad8  mov.b @r15,r0 */
        /* 8c09dada  shll2 r0 */
        /* 8c09dadc  mov.l @(r0,r8),r3 */
        r3 = rd32(((u32)(s32)(s8)rd8(r15) << 2) + r8);
        /* 8c09dade  mov.l r3,@(4,r15) */
        wr32(r15 + 4u, r3);
        /* 8c09dae0  add r3,r11 */
        r11 += r3;
        /* 8c09dae2  shll16 r3 */
        r3 <<= 16;
        /* 8c09dae4  add r6,r3 */
        r3 += r6;
        /* 8c09dae6  and r7,r6 */
        r6 &= r7;
        /* 8c09dae8  mov.l r3,@(4,r14) */
        sq_wr32(&sq, r14 + 4u, r3);
        /* 8c09daea  mov.l @(0x8c09db9c),r3 */
        /* 8c09daec  mov.l @r13+,r2 */
        r2 = rd32(r13);
        /* 8c09daee  and r3,r2 */
        r2 &= 0xff00ff00u;
        /* 8c09daf0  mov.b @r10,r1 */
        r1 = (u32)(s32)(s8)rd8(r10);
        /* 8c09daf2  add r2,r6 */
        r6 += r2;
        /* 8c09daf4  shar r1 */
        r1 = (u32)((s32)r1 >> 1);
        /* 8c09daf6  mov.b r1,@r15 */
        wr8(r15, (u8)r1);
        /* 8c09daf8  mov.b @r10+,r0 */
        r0 = (u32)(s32)(s8)rd8(r10);
        r10 += 1u;
        r13 += 4u;
        /* 8c09dafa  tst #0x01,r0 */
        /* 8c09dafc  bt 0x8c09db08 */
        if ((r0 & 0x01u) != 0) {
            /* 8c09dafe  mov.b @r9+,r10 */
            r10 = (u32)(s32)(s8)rd8(r9);
            /* 8c09db00  mov.l @r4,r2 */
            r2 = rd32(param_1);
            /* 8c09db02  shll2 r10 */
            r10 <<= 3;
            /* 8c09db04  shll r10 */
            /* 8c09db06  add r2,r10 */
            r10 += r2;
            r9 += 1u;
        }
        /* 8c09db08  mov.b @r15,r0 */
        /* 8c09db0a  shll2 r0 */
        /* 8c09db0c  mov.l @(r0,r8),r3 */
        r3 = rd32(((u32)(s32)(s8)rd8(r15) << 2) + r8);
        /* 8c09db0e  add r3,r11 */
        r11 += r3;
        /* 8c09db10  mov.b @r10,r2 */
        /* 8c09db12  shar r2 */
        r2 = (u32)((s32)(u32)(s32)(s8)rd8(r10) >> 1);
        /* 8c09db14  mov.b r2,@r15 */
        wr8(r15, (u8)r2);
        /* 8c09db16  mov.b @r10+,r0 */
        r0 = (u32)(s32)(s8)rd8(r10);
        r10 += 1u;
        /* 8c09db18  tst #0x01,r0 */
        t = (r0 & 0x01u) == 0;
        /* 8c09db1a  bt/s 0x8c09db28; 8c09db1c  add r11,r6 */
        r6 += r11;
        if (!t) {
            /* 8c09db1e  mov.b @r9+,r10 */
            r10 = (u32)(s32)(s8)rd8(r9);
            /* 8c09db20  mov.l @r4,r3 */
            r3 = rd32(param_1);
            /* 8c09db22  shll2 r10 */
            r10 <<= 3;
            /* 8c09db24  shll r10 */
            /* 8c09db26  add r3,r10 */
            r10 += r3;
            r9 += 1u;
        }
        /* 8c09db28  mov.b @r15,r0 */
        /* 8c09db2a  shll2 r0 */
        /* 8c09db2c  mov.l @(r0,r8),r3 */
        r3 = rd32(((u32)(s32)(s8)rd8(r15) << 2) + r8);
        /* 8c09db2e  mov.l r3,@(4,r15) */
        wr32(r15 + 4u, r3);
        /* 8c09db30  add r3,r11 */
        r11 += r3;
        /* 8c09db32  shll16 r3 */
        r3 <<= 16;
        /* 8c09db34  add r6,r3 */
        r3 += r6;
        /* 8c09db36  and r7,r6 */
        r6 &= r7;
        /* 8c09db38  mov.l r3,@(8,r14) */
        sq_wr32(&sq, r14 + 8u, r3);
        /* 8c09db3a  mov.l @(0x8c09db9c),r3 */
        /* 8c09db3c  mov.l @r13+,r2 */
        r2 = rd32(r13);
        /* 8c09db3e  and r3,r2 */
        r2 &= 0xff00ff00u;
        /* 8c09db40  mov.b @r10,r1 */
        r1 = (u32)(s32)(s8)rd8(r10);
        /* 8c09db42  add r2,r6 */
        r6 += r2;
        /* 8c09db44  shar r1 */
        r1 = (u32)((s32)r1 >> 1);
        /* 8c09db46  mov.b r1,@r15 */
        wr8(r15, (u8)r1);
        /* 8c09db48  mov.b @r10+,r0 */
        r0 = (u32)(s32)(s8)rd8(r10);
        r10 += 1u;
        r13 += 4u;
        /* 8c09db4a  tst #0x01,r0 */
        /* 8c09db4c  bt 0x8c09db58 */
        if ((r0 & 0x01u) != 0) {
            /* 8c09db4e  mov.b @r9+,r10 */
            r10 = (u32)(s32)(s8)rd8(r9);
            /* 8c09db50  mov.l @r4,r2 */
            r2 = rd32(param_1);
            /* 8c09db52  shll2 r10 */
            r10 <<= 3;
            /* 8c09db54  shll r10 */
            /* 8c09db56  add r2,r10 */
            r10 += r2;
            r9 += 1u;
        }
        /* 8c09db58  mov.b @r15,r0 */
        /* 8c09db5a  shll2 r0 */
        /* 8c09db5c  mov.l @(r0,r8),r3 */
        r3 = rd32(((u32)(s32)(s8)rd8(r15) << 2) + r8);
        /* 8c09db5e  add r3,r11 */
        r11 += r3;
        /* 8c09db60  mov.b @r10,r0 */
        /* 8c09db62  shar r0 */
        r0 = (u32)((s32)(u32)(s32)(s8)rd8(r10) >> 1);
        /* 8c09db64  mov.b r0,@(4,r15) */
        wr8(r15 + 4u, (u8)r0);
        /* 8c09db66  mov.b @r10+,r0 */
        r0 = (u32)(s32)(s8)rd8(r10);
        r10 += 1u;
        /* 8c09db68  tst #0x01,r0 */
        t = (r0 & 0x01u) == 0;
        /* 8c09db6a  bt/s 0x8c09db78; 8c09db6c  add r11,r6 */
        r6 += r11;
        if (!t) {
            /* 8c09db6e  mov.b @r9+,r10 */
            r10 = (u32)(s32)(s8)rd8(r9);
            /* 8c09db70  mov.l @r4,r3 */
            r3 = rd32(param_1);
            /* 8c09db72  shll2 r10 */
            r10 <<= 3;
            /* 8c09db74  shll r10 */
            /* 8c09db76  add r3,r10 */
            r10 += r3;
            r9 += 1u;
        }
        /* 8c09db78  mov.b @(4,r15),r0 */
        r0 = (u32)(s32)(s8)rd8(r15 + 4u);
        /* 8c09db7a  dt r5 */
        r5 -= 1u; t = r5 == 0;
        /* 8c09db7c  shll2 r0 */
        r0 <<= 2;
        /* 8c09db7e  mov.l @(r0,r8),r3 */
        r3 = rd32(r0 + r8);
        /* 8c09db80  mov.l r3,@r15 */
        wr32(r15, r3);
        /* 8c09db82  add r3,r11 */
        r11 += r3;
        /* 8c09db84  shll16 r3 */
        r3 <<= 16;
        /* 8c09db86  add r6,r3 */
        r3 += r6;
        /* 8c09db88  mov.l r3,@(12,r14) */
        sq_wr32(&sq, r14 + 12u, r3);
        /* 8c09db8a  bt/s 0x8c09db92; 8c09db8c  add #16,r14 */
        r14 += 16u;
        if (t) break;
        /* 8c09db8e  bra 0x8c09da10; 8c09db90  nop */
    }
    /* 8c09db92  mov.l @(16,r4),r6 */
    r6 = rd32(param_1 + 16u);
    /* 8c09db94  jmp @r6; 8c09db96  add #8,r15 */
    { u32 g_ = r6;
    r15 += 8u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14);
    a.r[0] = param_1;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    a.fr[5] = fr9;
    a.fr[6] = fr10;
    a.fr[7] = fr11;
    a.s[0] = rd32(r15);
    a.s[1] = rd32(r15 + 4u);
    a.s[2] = rd32(r15 + 8u);
    a.s[3] = rd32(r15 + 12u);
    a.s[4] = rd32(r15 + 16u);
    a.s[5] = rd32(r15 + 20u);
    a.s[6] = rd32(r15 + 24u);
    a.s[7] = rd32(r15 + 28u);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    a.rlo[2] = r2;
    a.rlo[3] = r3;
    r0 = tc_call(g_, &a);
    return;
    }
}
