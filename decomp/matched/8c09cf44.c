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

static void body_sz1(s32 param_1, s32 param_2)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r5 = 0, r6 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0;
    f32 fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    SqQueues sq;
    sq_start(&sq, sh4_r(14));
    r6 = (u32)param_2;
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    fr4 = sh4_fr(4);
    fr5 = sh4_fr(5);
    fr6 = sh4_fr(6);
    fr7 = sh4_fr(7);
    fr8 = sh4_fr(8);
    fr9 = sh4_fr(9);
    fr10 = sh4_fr(10);
    fr11 = sh4_fr(11);
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r5; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c09cf44  mov.l @(4,r4),r7 */
    r7 = rd32((u32)param_1 + 4u);
    /* 8c09cf46  mov.b @(2,r7),r0 */
    /* 8c09cf48  extu.b r0,r5 */
    r5 = (u32)(s32)(s8)rd8(r7 + 2u) & 0xffu;
    /* 8c09cf4a  mov.w @r7,r0 */
    r0 = (u32)(s32)(s16)rd16(r7);
    /* 8c09cf4c  mov.l @(8,r4),r3 */
    r3 = rd32((u32)param_1 + 8u);
    /* 8c09cf4e  shar r0 */
    t = r0 & 1u;
    /* 8c09cf50  bf/s 0x8c09cf5a; 8c09cf52  mov #0,r0 */
    r0 = 0x0u;
    if (t) {
        /* 8c09cf54  mov.l @(4,r7),r2 */
        /* 8c09cf56  mov r14,r13 */
        /* 8c09cf58  add r2,r13 */
        r13 = r14 + rd32(r7 + 4u);
    }
    do {
        /* 8c09cf5a  extu.b r0,r1 */
        r1 = r0 & 0xffu;
        /* 8c09cf5c  mov.w @(8,r7),r0 */
        r0 = (u32)(s32)(s16)rd16(r7 + 8u);
        /* 8c09cf5e  add #8,r7 */
        /* 8c09cf60  add r1,r5 */
        r5 += r1;
        /* 8c09cf62  shar r0 */
        t = r0 & 1u; r0 = (u32)((s32)r0 >> 1);
        /* 8c09cf64  bt/s 0x8c09cf6e; 8c09cf66  mov.l @(r0,r3),r2 */
        r2 = rd32(r0 + r3);
        r7 += 8u;
        if (t) break;
        /* 8c09cf68  cmp/eq r2,r6 */
        t = r6 == r2;
        /* 8c09cf6a  bt/s 0x8c09cf5a; 8c09cf6c  mov.b @(2,r7),r0 */
        r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    } while (t);
    /* 8c09cf6e  mov.l r7,@(4,r4) */
    sq_wr32(&sq, (u32)param_1 + 4u, r7);
    /* 8c09cf70  mov.l r2,@(16,r4) */
    sq_wr32(&sq, (u32)param_1 + 16u, r2);
    /* 8c09cf72  mov #4,r0 */
    /* 8c09cf74  shlr r5 */
    r5 >>= 1;
    /* 8c09cf76  tst r0,r13 */
    t = (r13 & 0x4u) == 0;
    /* 8c09cf78  nop */
    /* 8c09cf7a  bf/s 0x8c09cf96; 8c09cf7c  pref @r14 */
    sq_pref(&sq, r14);
    if (!t) {
        do {
            /* 8c09cf96  mov.l @r13+,r1 */
            r1 = rd32(r13);
            r13 += 4u;
            /* 8c09cf98  mov.l @r13+,r2 */
            r2 = rd32(r13);
            r13 += 4u;
            /* 8c09cf9a  mov.l r1,@r14 */
            sq_wr32(&sq, r14, r1);
            /* 8c09cf9c  mov.l r2,@(4,r14) */
            sq_wr32(&sq, r14 + 4u, r2);
            /* 8c09cf9e  mov.l @r13+,r1 */
            r1 = rd32(r13);
            r13 += 4u;
            /* 8c09cfa0  mov.l @r13+,r2 */
            r2 = rd32(r13);
            r13 += 4u;
            /* 8c09cfa2  mov.l r1,@(8,r14) */
            sq_wr32(&sq, r14 + 8u, r1);
            /* 8c09cfa4  mov.l r2,@(12,r14) */
            sq_wr32(&sq, r14 + 12u, r2);
            /* 8c09cfa6  dt r5 */
            r5 -= 1u; t = r5 == 0;
            /* 8c09cfa8  nop */
            /* 8c09cfaa  bf/s 0x8c09cf96; 8c09cfac  add #16,r14 */
            r14 += 16u;
        } while (!t);
    } else {
        /* 8c09cf7e  add #-8,r14 */
        r14 -= 8u;
        do {
            /* 8c09cf80  fmov @r13+,xd0 */
            sh4_set_xf(0, rdf32(r13));
            sh4_set_xf(1, rdf32(r13 + 4u));
            r13 += 8u;
            /* 8c09cf82  add #8,r14 */
            r14 += 8u;
            /* 8c09cf84  fmov @r13+,xd2 */
            sh4_set_xf(2, rdf32(r13));
            sh4_set_xf(3, rdf32(r13 + 4u));
            r13 += 8u;
            /* 8c09cf86  nop */
            /* 8c09cf88  dt r5 */
            r5 -= 1u; t = r5 == 0;
            /* 8c09cf8a  fmov xd0,@r14 */
            sq_wrf32(&sq, r14, sh4_xf(0));
            sq_wrf32(&sq, r14 + 4u, sh4_xf(1));
            /* 8c09cf8c  add #8,r14 */
            r14 += 8u;
            /* 8c09cf8e  bf/s 0x8c09cf80; 8c09cf90  fmov xd2,@r14 */
            sq_wrf32(&sq, r14, sh4_xf(2));
            sq_wrf32(&sq, r14 + 4u, sh4_xf(3));
        } while (!t);
        /* 8c09cf92  bra 0x8c09cfae; 8c09cf94  add #8,r14 */
        r14 += 8u;
    }
    /* 8c09cfae  mov.l @(12,r4),r0 */
    r0 = rd32((u32)param_1 + 12u);
    /* 8c09cfb0  mov #-4,r1 */
    /* 8c09cfb2  add r14,r1 */
    r1 = 0xfffffffcu + r14;
    /* 8c09cfb4  mov.l @r1,r2 */
    r2 = rd32(r1);
    /* 8c09cfb6  mov r2,r12 */
    r12 = r2;
    /* 8c09cfb8  neg r0,r0 */
    /* 8c09cfba  shll2 r0 */
    r0 = (0u - r0) << 2;
    /* 8c09cfbc  mov.l @(0x8c09d190),r6 */
    /* 8c09cfbe  shlr16 r2 */
    r2 >>= 16;
    /* 8c09cfc0  mov.l @(r0,r1),r1 */
    r1 = rd32(r0 + r1);
    /* 8c09cfc2  and r6,r12 */
    r12 &= 0x00ff00ffu;
    /* 8c09cfc4  mov r1,r3 */
    /* 8c09cfc6  and r6,r3 */
    r3 = r1 & 0x00ff00ffu;
    /* 8c09cfc8  mov r2,r11 */
    /* 8c09cfca  sub r3,r12 */
    r12 -= r3;
    /* 8c09cfcc  shlr8 r6 */
    r6 = 0x00ff00ffu >> 8;
    /* 8c09cfce  shlr16 r1 */
    r1 >>= 16;
    /* 8c09cfd0  and r6,r11 */
    r11 = r2 & r6;
    /* 8c09cfd2  and r6,r1 */
    r1 &= r6;
    /* 8c09cfd4  mov.l @(16,r4),r6 */
    r6 = rd32((u32)param_1 + 16u);
    /* 8c09cfd6  sub r1,r11 */
    r11 -= r1;
    /* 8c09cfd8  mov r11,r3 */
    /* 8c09cfda  shll16 r3 */
    r3 = r11 << 16;
    /* 8c09cfdc  jmp @r6; 8c09cfde  add r3,r11 */
    { u32 g_ = r6;
    r11 += r3;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14);
    a.r[0] = (u32)param_1;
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

static void body_sz0(s32 param_1, s32 param_2)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r5 = 0, r6 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0;
    f32 fr1 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    SqQueues sq;
    sq_start(&sq, sh4_r(14));
    r6 = (u32)param_2;
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    fr1 = sh4_fr(1);
    fr3 = sh4_fr(3);
    fr4 = sh4_fr(4);
    fr5 = sh4_fr(5);
    fr6 = sh4_fr(6);
    fr7 = sh4_fr(7);
    fr8 = sh4_fr(8);
    fr9 = sh4_fr(9);
    fr10 = sh4_fr(10);
    fr11 = sh4_fr(11);
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r5; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)fr1; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c09cf44  mov.l @(4,r4),r7 */
    r7 = rd32((u32)param_1 + 4u);
    /* 8c09cf46  mov.b @(2,r7),r0 */
    /* 8c09cf48  extu.b r0,r5 */
    r5 = (u32)(s32)(s8)rd8(r7 + 2u) & 0xffu;
    /* 8c09cf4a  mov.w @r7,r0 */
    r0 = (u32)(s32)(s16)rd16(r7);
    /* 8c09cf4c  mov.l @(8,r4),r3 */
    r3 = rd32((u32)param_1 + 8u);
    /* 8c09cf4e  shar r0 */
    t = r0 & 1u;
    /* 8c09cf50  bf/s 0x8c09cf5a; 8c09cf52  mov #0,r0 */
    r0 = 0x0u;
    if (t) {
        /* 8c09cf54  mov.l @(4,r7),r2 */
        /* 8c09cf56  mov r14,r13 */
        /* 8c09cf58  add r2,r13 */
        r13 = r14 + rd32(r7 + 4u);
    }
    do {
        /* 8c09cf5a  extu.b r0,r1 */
        r1 = r0 & 0xffu;
        /* 8c09cf5c  mov.w @(8,r7),r0 */
        r0 = (u32)(s32)(s16)rd16(r7 + 8u);
        /* 8c09cf5e  add #8,r7 */
        /* 8c09cf60  add r1,r5 */
        r5 += r1;
        /* 8c09cf62  shar r0 */
        t = r0 & 1u; r0 = (u32)((s32)r0 >> 1);
        /* 8c09cf64  bt/s 0x8c09cf6e; 8c09cf66  mov.l @(r0,r3),r2 */
        r2 = rd32(r0 + r3);
        r7 += 8u;
        if (t) break;
        /* 8c09cf68  cmp/eq r2,r6 */
        t = r6 == r2;
        /* 8c09cf6a  bt/s 0x8c09cf5a; 8c09cf6c  mov.b @(2,r7),r0 */
        r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    } while (t);
    /* 8c09cf6e  mov.l r7,@(4,r4) */
    sq_wr32(&sq, (u32)param_1 + 4u, r7);
    /* 8c09cf70  mov.l r2,@(16,r4) */
    sq_wr32(&sq, (u32)param_1 + 16u, r2);
    /* 8c09cf72  mov #4,r0 */
    /* 8c09cf74  shlr r5 */
    r5 >>= 1;
    /* 8c09cf76  tst r0,r13 */
    t = (r13 & 0x4u) == 0;
    /* 8c09cf78  nop */
    /* 8c09cf7a  bf/s 0x8c09cf96; 8c09cf7c  pref @r14 */
    sq_pref(&sq, r14);
    if (!t) {
        do {
            /* 8c09cf96  mov.l @r13+,r1 */
            r1 = rd32(r13);
            r13 += 4u;
            /* 8c09cf98  mov.l @r13+,r2 */
            r2 = rd32(r13);
            r13 += 4u;
            /* 8c09cf9a  mov.l r1,@r14 */
            sq_wr32(&sq, r14, r1);
            /* 8c09cf9c  mov.l r2,@(4,r14) */
            sq_wr32(&sq, r14 + 4u, r2);
            /* 8c09cf9e  mov.l @r13+,r1 */
            r1 = rd32(r13);
            r13 += 4u;
            /* 8c09cfa0  mov.l @r13+,r2 */
            r2 = rd32(r13);
            r13 += 4u;
            /* 8c09cfa2  mov.l r1,@(8,r14) */
            sq_wr32(&sq, r14 + 8u, r1);
            /* 8c09cfa4  mov.l r2,@(12,r14) */
            sq_wr32(&sq, r14 + 12u, r2);
            /* 8c09cfa6  dt r5 */
            r5 -= 1u; t = r5 == 0;
            /* 8c09cfa8  nop */
            /* 8c09cfaa  bf/s 0x8c09cf96; 8c09cfac  add #16,r14 */
            r14 += 16u;
        } while (!t);
    } else {
        /* 8c09cf7e  add #-8,r14 */
        r14 -= 8u;
        do {
            /* 8c09cf80  fmov.s @r13+,fr1 */
            fr1 = rdf32(r13);
            r13 += 4u;
            /* 8c09cf82  add #8,r14 */
            r14 += 8u;
            /* 8c09cf84  fmov.s @r13+,fr3 */
            fr3 = rdf32(r13);
            r13 += 4u;
            /* 8c09cf86  nop */
            /* 8c09cf88  dt r5 */
            r5 -= 1u; t = r5 == 0;
            /* 8c09cf8a  fmov.s fr1,@r14 */
            sq_wrf32(&sq, r14, fr1);
            /* 8c09cf8c  add #8,r14 */
            r14 += 8u;
            /* 8c09cf8e  bf/s 0x8c09cf80; 8c09cf90  fmov.s fr3,@r14 */
            sq_wrf32(&sq, r14, fr3);
        } while (!t);
        /* 8c09cf92  bra 0x8c09cfae; 8c09cf94  add #8,r14 */
        r14 += 8u;
    }
    /* 8c09cfae  mov.l @(12,r4),r0 */
    r0 = rd32((u32)param_1 + 12u);
    /* 8c09cfb0  mov #-4,r1 */
    /* 8c09cfb2  add r14,r1 */
    r1 = 0xfffffffcu + r14;
    /* 8c09cfb4  mov.l @r1,r2 */
    r2 = rd32(r1);
    /* 8c09cfb6  mov r2,r12 */
    r12 = r2;
    /* 8c09cfb8  neg r0,r0 */
    /* 8c09cfba  shll2 r0 */
    r0 = (0u - r0) << 2;
    /* 8c09cfbc  mov.l @(0x8c09d190),r6 */
    /* 8c09cfbe  shlr16 r2 */
    r2 >>= 16;
    /* 8c09cfc0  mov.l @(r0,r1),r1 */
    r1 = rd32(r0 + r1);
    /* 8c09cfc2  and r6,r12 */
    r12 &= 0x00ff00ffu;
    /* 8c09cfc4  mov r1,r3 */
    /* 8c09cfc6  and r6,r3 */
    r3 = r1 & 0x00ff00ffu;
    /* 8c09cfc8  mov r2,r11 */
    /* 8c09cfca  sub r3,r12 */
    r12 -= r3;
    /* 8c09cfcc  shlr8 r6 */
    r6 = 0x00ff00ffu >> 8;
    /* 8c09cfce  shlr16 r1 */
    r1 >>= 16;
    /* 8c09cfd0  and r6,r11 */
    r11 = r2 & r6;
    /* 8c09cfd2  and r6,r1 */
    r1 &= r6;
    /* 8c09cfd4  mov.l @(16,r4),r6 */
    r6 = rd32((u32)param_1 + 16u);
    /* 8c09cfd6  sub r1,r11 */
    r11 -= r1;
    /* 8c09cfd8  mov r11,r3 */
    /* 8c09cfda  shll16 r3 */
    r3 = r11 << 16;
    /* 8c09cfdc  jmp @r6; 8c09cfde  add r3,r11 */
    { u32 g_ = r6;
    r11 += r3;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_fr(1, fr1); sh4_set_fr(3, fr3);
    a.r[0] = (u32)param_1;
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

/* The FPSCR.SZ its caller runs it with picks the body (fmov moves 64-bit pairs while SZ is 1). */
void fn_8c09cf44(s32 param_1, s32 param_2)
{
    if (sh4_sz())
        { body_sz1(param_1, param_2); return; }
    body_sz0(param_1, param_2);
}
