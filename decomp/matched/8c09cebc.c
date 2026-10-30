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
    /* 8c09cebc  mov.l @(4,r4),r7 */
    r7 = rd32((u32)param_1 + 4u);
    /* 8c09cebe  mov.b @(2,r7),r0 */
    /* 8c09cec0  extu.b r0,r5 */
    r5 = (u32)(s32)(s8)rd8(r7 + 2u) & 0xffu;
    /* 8c09cec2  mov.w @r7,r0 */
    r0 = (u32)(s32)(s16)rd16(r7);
    /* 8c09cec4  mov.l @(8,r4),r3 */
    r3 = rd32((u32)param_1 + 8u);
    /* 8c09cec6  shar r0 */
    t = r0 & 1u;
    /* 8c09cec8  bf/s 0x8c09ced2; 8c09ceca  mov #0,r0 */
    r0 = 0x0u;
    if (t) {
        /* 8c09cecc  mov.l @(4,r7),r2 */
        /* 8c09cece  mov r14,r13 */
        /* 8c09ced0  add r2,r13 */
        r13 = r14 + rd32(r7 + 4u);
    }
    do {
        /* 8c09ced2  extu.b r0,r1 */
        r1 = r0 & 0xffu;
        /* 8c09ced4  mov.w @(8,r7),r0 */
        r0 = (u32)(s32)(s16)rd16(r7 + 8u);
        /* 8c09ced6  add #8,r7 */
        /* 8c09ced8  add r1,r5 */
        r5 += r1;
        /* 8c09ceda  shar r0 */
        t = r0 & 1u; r0 = (u32)((s32)r0 >> 1);
        /* 8c09cedc  bt/s 0x8c09cee6; 8c09cede  mov.l @(r0,r3),r2 */
        r2 = rd32(r0 + r3);
        r7 += 8u;
        if (t) break;
        /* 8c09cee0  cmp/eq r2,r6 */
        t = r6 == r2;
        /* 8c09cee2  bt/s 0x8c09ced2; 8c09cee4  mov.b @(2,r7),r0 */
        r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    } while (t);
    /* 8c09cee6  mov.l r7,@(4,r4) */
    sq_wr32(&sq, (u32)param_1 + 4u, r7);
    /* 8c09cee8  mov.l r2,@(16,r4) */
    sq_wr32(&sq, (u32)param_1 + 16u, r2);
    /* 8c09ceea  shar r5 */
    t = r5 & 1u; r5 = (u32)((s32)r5 >> 1);
    /* 8c09ceec  pref @r14 */
    sq_pref(&sq, r14);
    /* 8c09ceee  bf/s 0x8c09ce9c; 8c09cef0  mov #0,r1 */
    r1 = 0x0u;
    if (t) {
        /* 8c09cef2  fmov @r13+,xd0 */
        sh4_set_xf(0, rdf32(r13));
        sh4_set_xf(1, rdf32(r13 + 4u));
        r13 += 8u;
        /* 8c09cef4  cmp/pl r5 */
        t = (s32)r5 > 0;
        /* 8c09cef6  fmov xd0,@r14 */
        sq_wrf32(&sq, r14, sh4_xf(0));
        sq_wrf32(&sq, r14 + 4u, sh4_xf(1));
        /* 8c09cef8  bt/s 0x8c09ce9c; 8c09cefa  add #8,r14 */
        r14 += 8u;
        if (!t) {
            /* 8c09cefc  mov.l @(16,r4),r6 */
            r6 = rd32((u32)param_1 + 16u);
            /* 8c09cefe  mov r1,r12 */
            r12 = r1;
            /* 8c09cf00  jmp @r6; 8c09cf02  mov r1,r11 */
            { u32 g_ = r6;
            r11 = r1;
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
    }
    /* 8c09ce9c  pref @r14 */
    sq_pref(&sq, r14);
    /* 8c09ce9e  add #-8,r14 */
    r14 -= 8u;
    do {
        /* 8c09cea0  fmov @r13+,xd0 */
        sh4_set_xf(0, rdf32(r13));
        sh4_set_xf(1, rdf32(r13 + 4u));
        r13 += 8u;
        /* 8c09cea2  add #8,r14 */
        r14 += 8u;
        /* 8c09cea4  fmov @r13+,xd2 */
        sh4_set_xf(2, rdf32(r13));
        sh4_set_xf(3, rdf32(r13 + 4u));
        r13 += 8u;
        /* 8c09cea6  mov #0,r1 */
        r1 = 0x0u;
        /* 8c09cea8  dt r5 */
        r5 -= 1u; t = r5 == 0;
        /* 8c09ceaa  fmov xd0,@r14 */
        sq_wrf32(&sq, r14, sh4_xf(0));
        sq_wrf32(&sq, r14 + 4u, sh4_xf(1));
        /* 8c09ceac  add #8,r14 */
        r14 += 8u;
        /* 8c09ceae  bf/s 0x8c09cea0; 8c09ceb0  fmov xd2,@r14 */
        sq_wrf32(&sq, r14, sh4_xf(2));
        sq_wrf32(&sq, r14 + 4u, sh4_xf(3));
    } while (!t);
    /* 8c09ceb2  mov.l @(16,r4),r6 */
    r6 = rd32((u32)param_1 + 16u);
    /* 8c09ceb4  mov r1,r12 */
    r12 = r1;
    /* 8c09ceb6  add #8,r14 */
    r14 += 8u;
    /* 8c09ceb8  jmp @r6; 8c09ceba  mov r1,r11 */
    { u32 g_ = r6;
    r11 = r1;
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
    fr4 = sh4_fr(4);
    fr5 = sh4_fr(5);
    fr6 = sh4_fr(6);
    fr7 = sh4_fr(7);
    fr8 = sh4_fr(8);
    fr9 = sh4_fr(9);
    fr10 = sh4_fr(10);
    fr11 = sh4_fr(11);
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r5; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)fr1; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c09cebc  mov.l @(4,r4),r7 */
    r7 = rd32((u32)param_1 + 4u);
    /* 8c09cebe  mov.b @(2,r7),r0 */
    /* 8c09cec0  extu.b r0,r5 */
    r5 = (u32)(s32)(s8)rd8(r7 + 2u) & 0xffu;
    /* 8c09cec2  mov.w @r7,r0 */
    r0 = (u32)(s32)(s16)rd16(r7);
    /* 8c09cec4  mov.l @(8,r4),r3 */
    r3 = rd32((u32)param_1 + 8u);
    /* 8c09cec6  shar r0 */
    t = r0 & 1u;
    /* 8c09cec8  bf/s 0x8c09ced2; 8c09ceca  mov #0,r0 */
    r0 = 0x0u;
    if (t) {
        /* 8c09cecc  mov.l @(4,r7),r2 */
        /* 8c09cece  mov r14,r13 */
        /* 8c09ced0  add r2,r13 */
        r13 = r14 + rd32(r7 + 4u);
    }
    do {
        /* 8c09ced2  extu.b r0,r1 */
        r1 = r0 & 0xffu;
        /* 8c09ced4  mov.w @(8,r7),r0 */
        r0 = (u32)(s32)(s16)rd16(r7 + 8u);
        /* 8c09ced6  add #8,r7 */
        /* 8c09ced8  add r1,r5 */
        r5 += r1;
        /* 8c09ceda  shar r0 */
        t = r0 & 1u; r0 = (u32)((s32)r0 >> 1);
        /* 8c09cedc  bt/s 0x8c09cee6; 8c09cede  mov.l @(r0,r3),r2 */
        r2 = rd32(r0 + r3);
        r7 += 8u;
        if (t) break;
        /* 8c09cee0  cmp/eq r2,r6 */
        t = r6 == r2;
        /* 8c09cee2  bt/s 0x8c09ced2; 8c09cee4  mov.b @(2,r7),r0 */
        r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    } while (t);
    /* 8c09cee6  mov.l r7,@(4,r4) */
    sq_wr32(&sq, (u32)param_1 + 4u, r7);
    /* 8c09cee8  mov.l r2,@(16,r4) */
    sq_wr32(&sq, (u32)param_1 + 16u, r2);
    /* 8c09ceea  shar r5 */
    t = r5 & 1u; r5 = (u32)((s32)r5 >> 1);
    /* 8c09ceec  pref @r14 */
    sq_pref(&sq, r14);
    /* 8c09ceee  bf/s 0x8c09ce9c; 8c09cef0  mov #0,r1 */
    r1 = 0x0u;
    if (t) {
        /* 8c09cef2  fmov.s @r13+,fr1 */
        fr1 = rdf32(r13);
        r13 += 4u;
        /* 8c09cef4  cmp/pl r5 */
        t = (s32)r5 > 0;
        /* 8c09cef6  fmov.s fr1,@r14 */
        sq_wrf32(&sq, r14, fr1);
        /* 8c09cef8  bt/s 0x8c09ce9c; 8c09cefa  add #8,r14 */
        r14 += 8u;
        if (!t) {
            /* 8c09cefc  mov.l @(16,r4),r6 */
            r6 = rd32((u32)param_1 + 16u);
            /* 8c09cefe  mov r1,r12 */
            r12 = r1;
            /* 8c09cf00  jmp @r6; 8c09cf02  mov r1,r11 */
            { u32 g_ = r6;
            r11 = r1;
            sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_fr(1, fr1);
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
    }
    /* 8c09ce9c  pref @r14 */
    sq_pref(&sq, r14);
    /* 8c09ce9e  add #-8,r14 */
    r14 -= 8u;
    do {
        /* 8c09cea0  fmov.s @r13+,fr1 */
        fr1 = rdf32(r13);
        r13 += 4u;
        /* 8c09cea2  add #8,r14 */
        r14 += 8u;
        /* 8c09cea4  fmov.s @r13+,fr3 */
        fr3 = rdf32(r13);
        r13 += 4u;
        /* 8c09cea6  mov #0,r1 */
        r1 = 0x0u;
        /* 8c09cea8  dt r5 */
        r5 -= 1u; t = r5 == 0;
        /* 8c09ceaa  fmov.s fr1,@r14 */
        sq_wrf32(&sq, r14, fr1);
        /* 8c09ceac  add #8,r14 */
        r14 += 8u;
        /* 8c09ceae  bf/s 0x8c09cea0; 8c09ceb0  fmov.s fr3,@r14 */
        sq_wrf32(&sq, r14, fr3);
    } while (!t);
    /* 8c09ceb2  mov.l @(16,r4),r6 */
    r6 = rd32((u32)param_1 + 16u);
    /* 8c09ceb4  mov r1,r12 */
    r12 = r1;
    /* 8c09ceb6  add #8,r14 */
    r14 += 8u;
    /* 8c09ceb8  jmp @r6; 8c09ceba  mov r1,r11 */
    { u32 g_ = r6;
    r11 = r1;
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
void fn_8c09cebc(s32 param_1, s32 param_2)
{
    if (sh4_sz())
        { body_sz1(param_1, param_2); return; }
    body_sz0(param_1, param_2);
}
