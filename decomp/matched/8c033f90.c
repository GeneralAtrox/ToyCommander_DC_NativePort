#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c033f90(u32 param_2, u32 param_3, u32 param_4, s32 param_5)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r6 = (u32)param_4;
    r7 = (u32)param_5;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c033f90  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c033f92  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c033f94  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c033f96  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c033f98  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c033f9a  add #-72,r15 */
    r15 -= 72u;
    /* 8c033f9c  mov r7,r11 */
    r11 = r7;
    /* 8c033f9e  mov r4,r10 */
    r10 = r4;
    /* 8c033fa0  mov r10,r7 */
    /* 8c033fa2  mov r6,r4 */
    r4 = r6;
    /* 8c033fa4  add #36,r7 */
    r7 = r10 + 36u;
    /* 8c033fa6  mov r15,r13 */
    /* 8c033fa8  mov r7,r6 */
    /* 8c033faa  mov.l r5,@(40,r15) */
    wr32(r15 + 40u, r5);
    /* 8c033fac  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c033fae  add #60,r13 */
    r13 = r15 + 60u;
    /* 8c033fb0  fmov.s @r6+,fr6 */
    fr6 = rdf32(r7);
    r6 = r7 + 4u;
    /* 8c033fb2  mov r13,r5 */
    /* 8c033fb4  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c033fb6  mov r15,r3 */
    /* 8c033fb8  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c033fba  fsub fr6,fr8 */
    fr8 = fr8 - fr6;
    /* 8c033fbc  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c033fbe  mov r15,r2 */
    /* 8c033fc0  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c033fc2  fsub fr7,fr9 */
    fr9 = fr9 - fr7;
    /* 8c033fc4  add #8,r5 */
    r5 = r13 + 8u;
    /* 8c033fc6  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c033fc8  add #32,r3 */
    r3 = r15 + 32u;
    /* 8c033fca  add #36,r2 */
    r2 = r15 + 36u;
    /* 8c033fcc  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c033fce  fmov.s fr9,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr9);
    /* 8c033fd0  fmov.s fr8,@r13 */
    wrf32(r13, fr8);
    /* 8c033fd2  mov r15,r13 */
    /* 8c033fd4  add #60,r13 */
    r13 = r15 + 60u;
    /* 8c033fd6  mov.l r2,@(44,r15) */
    wr32(r15 + 44u, r2);
    /* 8c033fd8  mov.l r3,@(48,r15) */
    wr32(r15 + 48u, r3);
    /* 8c033fda  fmov.s @r13,fr4 */
    fr4 = rdf32(r13);
    /* 8c033fdc  mov #8,r0 */
    /* 8c033fde  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c033fe0  fmov.s @(r0,r13),fr5 */
    fr5 = rdf32(r13 + 0x8u);
    /* 8c033fe2  mov #56,r0 */
    r0 = 0x38u;
    /* 8c033fe4  mov r15,r3 */
    /* 8c033fe6  add #52,r3 */
    r3 = r15 + 52u;
    /* 8c033fe8  fmov fr5,fr3 */
    /* 8c033fea  fmul fr5,fr3 */
    fr3 = fr5 * fr5;
    /* 8c033fec  mov r3,r4 */
    /* 8c033fee  mov.l @(0x8c034108),r12 */
    r12 = 0x8c067fe0u;
    /* 8c033ff0  fmac fr0,fr4,fr3 */
    fr3 = sh4_fmac(fr0, fr4, fr3);
    /* 8c033ff2  fsqrt fr3 */
    fr3 = sh4_fsqrt_rm(fr3);
    /* 8c033ff4  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c033ff6  mov #4,r0 */
    /* 8c033ff8  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(r13 + 0x4u);
    /* 8c033ffa  mov #52,r0 */
    r0 = 0x34u;
    /* 8c033ffc  fneg fr3 */
    fr3 = -fr3;
    /* 8c033ffe  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c034000  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c034002  fmov.s @r4+,fr4 */
    fr4 = rdf32(r3);
    r4 = r3 + 4u;
    /* 8c034004  jsr @r12; 8c034006  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = 0;
    a.r[1] = r5;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    r0 = tc_call(0x8c067fe0u, &a);
    fr0 = u2f(r0);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c034008  mova @(0x8c03410c),r0 */
    /* 8c03400a  fmov.s @r0,fr3 */
    /* 8c03400c  mov #8,r0 */
    /* 8c03400e  fmul fr3,fr0 */
    /* 8c034010  ftrc fr0,fpul */
    fpul = (u32)sh4_ftrc((fr0 * rdf32(0x8c03410cu)));
    /* 8c034012  sts fpul,r3 */
    r3 = fpul;
    /* 8c034014  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c034016  mov.l @(48,r15),r2 */
    /* 8c034018  mov.l r3,@r2 */
    wr32(rd32(r15 + 48u), r3);
    /* 8c03401a  mov r15,r3 */
    /* 8c03401c  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(r13 + 0x8u);
    /* 8c03401e  mov #56,r0 */
    r0 = 0x38u;
    /* 8c034020  add #52,r3 */
    r3 = r15 + 52u;
    /* 8c034022  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c034024  mov r3,r4 */
    /* 8c034026  fmov.s @r13,fr3 */
    fr3 = rdf32(r13);
    /* 8c034028  mov #52,r0 */
    r0 = 0x34u;
    /* 8c03402a  fneg fr3 */
    fr3 = -fr3;
    /* 8c03402c  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c03402e  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c034030  fmov.s @r4+,fr4 */
    fr4 = rdf32(r3);
    r4 = r3 + 4u;
    /* 8c034032  jsr @r12; 8c034034  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    a.r[0] = r4;
    a.r[1] = r5;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    r0 = tc_call(r12, &a);
    fr0 = u2f(r0);
    r10 = sh4_r(10); r12 = sh4_r(12);
    /* 8c034036  mova @(0x8c03410c),r0 */
    /* 8c034038  mov r15,r5 */
    /* 8c03403a  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c03410cu);
    /* 8c03403c  mov #32,r0 */
    /* 8c03403e  add #60,r5 */
    r5 = r15 + 60u;
    /* 8c034040  mov r15,r13 */
    /* 8c034042  fmul fr3,fr0 */
    fr0 = fr0 * fr3;
    /* 8c034044  mov r5,r4 */
    /* 8c034046  add #8,r4 */
    r4 = r5 + 8u;
    /* 8c034048  add #60,r13 */
    r13 = r15 + 60u;
    /* 8c03404a  ftrc fr0,fpul */
    fpul = (u32)sh4_ftrc(fr0);
    /* 8c03404c  sts fpul,r3 */
    r3 = fpul;
    /* 8c03404e  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c034050  mov.l @(44,r15),r2 */
    /* 8c034052  mov.l r3,@r2 */
    wr32(rd32(r15 + 44u), r3);
    /* 8c034054  mov r15,r2 */
    /* 8c034056  fmov.s @(r0,r10),fr4 */
    fr4 = rdf32(r10 + 0x20u);
    /* 8c034058  mov #20,r0 */
    /* 8c03405a  fmov.s @(r0,r10),fr6 */
    fr6 = rdf32(r10 + 0x14u);
    /* 8c03405c  mov #8,r0 */
    /* 8c03405e  fmov.s @(r0,r10),fr5 */
    fr5 = rdf32(r10 + 0x8u);
    /* 8c034060  mov r15,r3 */
    /* 8c034062  mov #8,r0 */
    /* 8c034064  fmov.s fr4,@r4 */
    wrf32(r4, fr4);
    /* 8c034066  add #4,r3 */
    r3 = r15 + 4u;
    /* 8c034068  fmov.s fr6,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr6);
    /* 8c03406a  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c03406c  add #8,r2 */
    /* 8c03406e  mov.l r2,@(44,r15) */
    wr32(r15 + 44u, (r15 + 8u));
    /* 8c034070  mov.l r3,@(48,r15) */
    wr32(r15 + 48u, r3);
    /* 8c034072  fmov.s @r13,fr4 */
    fr4 = rdf32(r13);
    /* 8c034074  fmov.s @(r0,r13),fr5 */
    fr5 = rdf32(r13 + 0x8u);
    /* 8c034076  fmov fr5,fr3 */
    /* 8c034078  fmul fr5,fr3 */
    fr3 = fr5 * fr5;
    /* 8c03407a  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c03407c  mov #56,r0 */
    r0 = 0x38u;
    /* 8c03407e  mov r15,r3 */
    /* 8c034080  add #52,r3 */
    r3 = r15 + 52u;
    /* 8c034082  mov r3,r4 */
    /* 8c034084  fmac fr0,fr4,fr3 */
    fr3 = sh4_fmac(fr0, fr4, fr3);
    /* 8c034086  fsqrt fr3 */
    fr3 = sh4_fsqrt_rm(fr3);
    /* 8c034088  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c03408a  mov #4,r0 */
    /* 8c03408c  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(r13 + 0x4u);
    /* 8c03408e  mov #52,r0 */
    r0 = 0x34u;
    /* 8c034090  fneg fr3 */
    fr3 = -fr3;
    /* 8c034092  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c034094  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c034096  fmov.s @r4+,fr4 */
    fr4 = rdf32(r3);
    r4 = r3 + 4u;
    /* 8c034098  jsr @r12; 8c03409a  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    r0 = tc_call(r12, &a);
    fr0 = u2f(r0);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c03409c  mova @(0x8c03410c),r0 */
    /* 8c03409e  fmov.s @r0,fr3 */
    /* 8c0340a0  mov #8,r0 */
    /* 8c0340a2  fmul fr3,fr0 */
    /* 8c0340a4  ftrc fr0,fpul */
    fpul = (u32)sh4_ftrc((fr0 * rdf32(0x8c03410cu)));
    /* 8c0340a6  sts fpul,r3 */
    r3 = fpul;
    /* 8c0340a8  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c0340aa  mov.l @(48,r15),r2 */
    /* 8c0340ac  mov.l r3,@r2 */
    wr32(rd32(r15 + 48u), r3);
    /* 8c0340ae  mov r15,r3 */
    /* 8c0340b0  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(r13 + 0x8u);
    /* 8c0340b2  mov #56,r0 */
    r0 = 0x38u;
    /* 8c0340b4  add #52,r3 */
    r3 = r15 + 52u;
    /* 8c0340b6  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c0340b8  mov r3,r4 */
    /* 8c0340ba  fmov.s @r13,fr3 */
    fr3 = rdf32(r13);
    /* 8c0340bc  mov #52,r0 */
    r0 = 0x34u;
    /* 8c0340be  fneg fr3 */
    fr3 = -fr3;
    /* 8c0340c0  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c0340c2  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c0340c4  fmov.s @r4+,fr4 */
    fr4 = rdf32(r3);
    r4 = r3 + 4u;
    /* 8c0340c6  jsr @r12; 8c0340c8  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    a.r[0] = r4;
    a.r[1] = r5;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    r0 = tc_call(r12, &a);
    fr0 = u2f(r0);
    /* 8c0340ca  mova @(0x8c03410c),r0 */
    /* 8c0340cc  mov.l @(0x8c034110),r12 */
    r12 = 0x00010000u;
    /* 8c0340ce  fmov.s @r0,fr3 */
    /* 8c0340d0  fmul fr3,fr0 */
    /* 8c0340d2  ftrc fr0,fpul */
    fpul = (u32)sh4_ftrc((fr0 * rdf32(0x8c03410cu)));
    /* 8c0340d4  sts fpul,r3 */
    r3 = fpul;
    /* 8c0340d6  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c0340d8  mov.l @(44,r15),r2 */
    /* 8c0340da  mov.l r3,@r2 */
    wr32(rd32(r15 + 44u), r3);
    /* 8c0340dc  mov.l @(32,r15),r13 */
    r13 = rd32(r15 + 32u);
    /* 8c0340de  mov.l @(4,r15),r3 */
    r3 = rd32(r15 + 4u);
    /* 8c0340e0  mov.l @(0x8c034114),r2 */
    /* 8c0340e2  sub r3,r13 */
    r13 -= r3;
    /* 8c0340e4  cmp/gt r2,r13 */
    /* 8c0340e6  bf 0x8c0340ec */
    if ((s32)r13 > (s32)0x8000u) {
        /* 8c0340e8  bra 0x8c0340f4; 8c0340ea  sub r12,r13 */
        r13 -= r12;
    } else {
        /* 8c0340ec  mov.w @(0x8c034106),r1 */
        /* 8c0340ee  cmp/ge r1,r13 */
        /* 8c0340f0  bt 0x8c0340f4 */
        if ((s32)r13 < (s32)0xffff8000u) {
            /* 8c0340f2  add r12,r13 */
            r13 += r12;
        }
    }
    /* 8c0340f4  mov.l @(0x8c034118),r2 */
    /* 8c0340f6  jsr @r2; 8c0340f8  mov r13,r4 */
    r4 = r13;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r13;
    a.r[1] = r5;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c067f80u, &a);
    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c0340fa  cmp/gt r11,r0 */
    /* 8c0340fc  bt 0x8c03411c */
    if ((s32)r0 <= (s32)r11) {
        /* 8c0340fe  mov.l @(4,r15),r2 */
        /* 8c034100  add r13,r2 */
        r2 = rd32(r15 + 4u) + r13;
        /* 8c034102  bra 0x8c03412e; 8c034104  mov.l r2,@(4,r15) */
        wr32(r15 + 4u, r2);
    } else {
        /* 8c03411c  cmp/pl r13 */
        /* 8c03411e  bf 0x8c034128 */
        if ((s32)r13 > 0) {
            /* 8c034120  mov.l @(4,r15),r3 */
            /* 8c034122  add r11,r3 */
            r3 = rd32(r15 + 4u) + r11;
            /* 8c034124  bra 0x8c03412e; 8c034126  mov.l r3,@(4,r15) */
            wr32(r15 + 4u, r3);
        } else {
            /* 8c034128  mov.l @(4,r15),r1 */
            /* 8c03412a  sub r11,r1 */
            /* 8c03412c  mov.l r1,@(4,r15) */
            wr32(r15 + 4u, (rd32(r15 + 4u) - r11));
        }
    }
    /* 8c03412e  mov.l @(36,r15),r13 */
    r13 = rd32(r15 + 36u);
    /* 8c034130  mov.l @(8,r15),r3 */
    r3 = rd32(r15 + 8u);
    /* 8c034132  mov.l @(0x8c034168),r2 */
    /* 8c034134  sub r3,r13 */
    r13 -= r3;
    /* 8c034136  cmp/gt r2,r13 */
    /* 8c034138  bf 0x8c03413e */
    if ((s32)r13 > (s32)0x8000u) {
        /* 8c03413a  bra 0x8c034146; 8c03413c  sub r12,r13 */
        r13 -= r12;
    } else {
        /* 8c03413e  mov.w @(0x8c034164),r1 */
        /* 8c034140  cmp/ge r1,r13 */
        /* 8c034142  bt 0x8c034146 */
        if ((s32)r13 < (s32)0xffff8000u) {
            /* 8c034144  add r12,r13 */
            r13 += r12;
        }
    }
    /* 8c034146  mov.l @(0x8c03416c),r2 */
    /* 8c034148  jsr @r2; 8c03414a  mov r13,r4 */
    r4 = r13;
    sh4_set_r(13, r13);
    a.r[0] = r13;
    a.r[1] = r5;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c067f80u, &a);
    fr0 = u2f(r0);
    r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
    /* 8c03414c  cmp/gt r11,r0 */
    /* 8c03414e  bt 0x8c034158 */
    if ((s32)r0 <= (s32)r11) {
        /* 8c034150  mov.l @(8,r15),r2 */
        /* 8c034152  add r13,r2 */
        r2 = rd32(r15 + 8u) + r13;
        /* 8c034154  bra 0x8c034176; 8c034156  mov.l r2,@(8,r15) */
        wr32(r15 + 8u, r2);
    } else {
        /* 8c034158  cmp/pl r13 */
        /* 8c03415a  bf 0x8c034170 */
        if ((s32)r13 > 0) {
            /* 8c03415c  mov.l @(8,r15),r3 */
            /* 8c03415e  add r11,r3 */
            r3 = rd32(r15 + 8u) + r11;
            /* 8c034160  bra 0x8c034176; 8c034162  mov.l r3,@(8,r15) */
            wr32(r15 + 8u, r3);
        } else {
            /* 8c034170  mov.l @(8,r15),r1 */
            /* 8c034172  sub r11,r1 */
            /* 8c034174  mov.l r1,@(8,r15) */
            wr32(r15 + 8u, (rd32(r15 + 8u) - r11));
        }
    }
    /* 8c034176  mov.l @(4,r15),r1 */
    /* 8c034178  mov #24,r0 */
    /* 8c03417a  mov r15,r2 */
    /* 8c03417c  mov r15,r3 */
    /* 8c03417e  lds r1,fpul */
    fpul = rd32(r15 + 4u);
    /* 8c034180  add #12,r3 */
    r3 = r15 + 12u;
    /* 8c034182  add #28,r2 */
    r2 = r15 + 28u;
    /* 8c034184  fsca fpul,dr0 */
    sh4_fsca(fpul, &fr0, &fr1);
    /* 8c034186  fmov.s fr0,@r2 */
    wrf32(r2, fr0);
    /* 8c034188  mov r15,r2 */
    /* 8c03418a  fmov.s fr1,@r3 */
    wrf32(r3, fr1);
    /* 8c03418c  mov r15,r3 */
    /* 8c03418e  mov.l @(8,r15),r1 */
    r1 = rd32(r15 + 8u);
    /* 8c034190  add #24,r3 */
    r3 = r15 + 24u;
    /* 8c034192  add #20,r2 */
    r2 = r15 + 20u;
    /* 8c034194  lds r1,fpul */
    fpul = r1;
    /* 8c034196  fsca fpul,dr0 */
    sh4_fsca(fpul, &fr0, &fr1);
    /* 8c034198  fmov.s fr0,@r2 */
    wrf32(r2, fr0);
    /* 8c03419a  fmov.s fr1,@r3 */
    wrf32(r3, fr1);
    /* 8c03419c  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x18u);
    /* 8c03419e  mov #12,r0 */
    /* 8c0341a0  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0xcu);
    /* 8c0341a2  mov #28,r0 */
    /* 8c0341a4  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0x1cu);
    /* 8c0341a6  mov #20,r0 */
    /* 8c0341a8  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x14u);
    /* 8c0341aa  mov #12,r0 */
    /* 8c0341ac  fmov.s @(r0,r15),fr1 */
    fr1 = rdf32(r15 + 0xcu);
    /* 8c0341ae  fmul fr3,fr5 */
    fr5 = fr5 * fr3;
    /* 8c0341b0  fneg fr4 */
    fr4 = -fr4;
    /* 8c0341b2  fmul fr2,fr1 */
    /* 8c0341b4  fmov fr1,fr6 */
    fr6 = (fr1 * fr2);
    /* 8c0341b6  mov r10,r5 */
    /* 8c0341b8  add #24,r5 */
    r5 = r10 + 24u;
    /* 8c0341ba  mov r5,r4 */
    /* 8c0341bc  fneg fr6 */
    fr6 = -fr6;
    /* 8c0341be  add #8,r4 */
    r4 = r5 + 8u;
    /* 8c0341c0  mov r10,r6 */
    /* 8c0341c2  fmov.s fr5,@r4 */
    wrf32(r4, fr5);
    /* 8c0341c4  add #24,r6 */
    r6 = r10 + 24u;
    /* 8c0341c6  fmov.s fr4,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr4);
    /* 8c0341c8  mov r10,r7 */
    r7 = r10;
    /* 8c0341ca  fmov.s fr6,@r5 */
    wrf32(r5, fr6);
    /* 8c0341cc  mov r10,r5 */
    /* 8c0341ce  add #12,r5 */
    r5 = r10 + 12u;
    /* 8c0341d0  fldi0 fr4 */
    fr4 = 0.0f;
    /* 8c0341d2  mov r5,r4 */
    /* 8c0341d4  add #8,r4 */
    r4 = r5 + 8u;
    /* 8c0341d6  fmov fr4,fr5 */
    fr5 = fr4;
    /* 8c0341d8  fmov.s fr5,@r4 */
    wrf32(r4, fr5);
    /* 8c0341da  fldi1 fr6 */
    fr6 = 1.0f;
    /* 8c0341dc  fmov.s fr6,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr6);
    /* 8c0341de  mov r10,r4 */
    /* 8c0341e0  add #12,r4 */
    r4 = r10 + 12u;
    /* 8c0341e2  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c0341e4  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c0341e6  mov r10,r5 */
    /* 8c0341e8  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c0341ea  add #8,r5 */
    r5 = r10 + 8u;
    /* 8c0341ec  fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4u;
    /* 8c0341ee  fmov.s @r4+,fr10 */
    fr10 = rdf32(r4);
    r4 += 4u;
    /* 8c0341f0  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c0341f2  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c0341f4  fmov fr10,fr3 */
    /* 8c0341f6  fmul fr4,fr3 */
    fr3 = fr10 * fr4;
    /* 8c0341f8  fmov fr5,fr2 */
    fr2 = fr5;
    /* 8c0341fa  fmul fr7,fr10 */
    fr10 = fr10 * fr7;
    /* 8c0341fc  mov.l @(0x8c0343f0),r2 */
    /* 8c0341fe  fmul fr7,fr5 */
    fr5 = fr5 * fr7;
    /* 8c034200  fmul fr6,fr2 */
    fr2 = fr2 * fr6;
    /* 8c034202  fmov fr3,fr8 */
    fr8 = fr3;
    /* 8c034204  fmov fr9,fr3 */
    fr3 = fr9;
    /* 8c034206  fmul fr6,fr9 */
    fr9 = fr9 * fr6;
    /* 8c034208  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c03420a  fsub fr2,fr8 */
    fr8 = fr8 - fr2;
    /* 8c03420c  fmov fr9,fr4 */
    /* 8c03420e  fsub fr10,fr4 */
    fr4 = fr9 - fr10;
    /* 8c034210  fsub fr3,fr5 */
    fr5 = fr5 - fr3;
    /* 8c034212  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c034214  fmov.s fr5,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr5);
    /* 8c034216  mov r7,r5 */
    /* 8c034218  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c03421a  jsr @r2; 8c03421c  mov r7,r4 */
    r4 = r7;
    a.r[0] = r7;
    a.r[1] = r7;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c0612f4u, &a);
    r10 = sh4_r(10);
    /* 8c03421e  mov r10,r4 */
    /* 8c034220  mov r10,r5 */
    /* 8c034222  fmov.s @r5+,fr7 */
    fr7 = rdf32(r10);
    r5 = r10 + 4u;
    /* 8c034224  add #24,r4 */
    r4 = r10 + 24u;
    /* 8c034226  fmov.s @r4+,fr10 */
    fr10 = rdf32(r4);
    r4 += 4u;
    /* 8c034228  mov r10,r7 */
    /* 8c03422a  fmov.s @r5+,fr6 */
    fr6 = rdf32(r5);
    r5 += 4u;
    /* 8c03422c  add #12,r7 */
    r7 = r10 + 12u;
    /* 8c03422e  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c034230  mov r7,r6 */
    /* 8c034232  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c034234  add #8,r6 */
    r6 = r7 + 8u;
    /* 8c034236  fmov fr9,fr3 */
    fr3 = fr9;
    /* 8c034238  fmul fr7,fr9 */
    fr9 = fr9 * fr7;
    /* 8c03423a  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c03423c  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c03423e  mov r10,r5 */
    /* 8c034240  add #12,r5 */
    r5 = r10 + 12u;
    /* 8c034242  fmov fr5,fr2 */
    fr2 = fr5;
    /* 8c034244  fmul fr7,fr5 */
    fr5 = fr5 * fr7;
    /* 8c034246  fmul fr6,fr2 */
    fr2 = fr2 * fr6;
    /* 8c034248  fmov fr3,fr8 */
    fr8 = fr3;
    /* 8c03424a  fmov fr10,fr3 */
    fr3 = fr10;
    /* 8c03424c  fmul fr6,fr10 */
    fr10 = fr10 * fr6;
    /* 8c03424e  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c034250  fsub fr2,fr8 */
    fr8 = fr8 - fr2;
    /* 8c034252  fmov fr10,fr4 */
    /* 8c034254  fsub fr9,fr4 */
    fr4 = fr10 - fr9;
    /* 8c034256  fsub fr3,fr5 */
    fr5 = fr5 - fr3;
    /* 8c034258  fmov.s fr4,@r6 */
    wrf32(r6, fr4);
    /* 8c03425a  fmov.s fr5,@-r6 */
    r6 -= 4u;
    wrf32(r6, fr5);
    /* 8c03425c  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c03425e  mov.l @(0x8c0343f0),r2 */
    /* 8c034260  mov r10,r4 */
    r4 = r10;
    /* 8c034262  jsr @r2; 8c034264  add #12,r4 */
    r4 += 12u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c0612f4u, &a);
    /* 8c034266  mov.l @(0x8c0343f4),r3 */
    /* 8c034268  jsr @r3; 8c03426a  mov.l @(40,r15),r4 */
    r4 = rd32(r15 + 40u);
    a.r[0] = r4;
    a.r[1] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c0612e4u, &a);
    fr0 = u2f(r0);
    r10 = sh4_r(10);
    /* 8c03426c  fsqrt fr0 */
    fr0 = sh4_fsqrt_rm(fr0);
    /* 8c03426e  mov r10,r5 */
    /* 8c034270  add #24,r5 */
    r5 = r10 + 24u;
    /* 8c034272  mov.l @(0x8c0343f8),r2 */
    /* 8c034274  mov #16,r0 */
    r0 = 0x10u;
    /* 8c034276  fmov fr0,fr3 */
    fr3 = fr0;
    /* 8c034278  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c03427a  fmov.s @r5+,fr5 */
    fr5 = rdf32(r5);
    r5 += 4u;
    /* 8c03427c  mov.l @(40,r15),r6 */
    r6 = rd32(r15 + 40u);
    /* 8c03427e  fmov.s @r5+,fr6 */
    fr6 = rdf32(r5);
    r5 += 4u;
    /* 8c034280  fmul fr3,fr5 */
    fr5 = fr5 * fr3;
    /* 8c034282  mov r6,r4 */
    /* 8c034284  add #8,r4 */
    r4 = r6 + 8u;
    /* 8c034286  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c034288  fmul fr3,fr6 */
    fr6 = fr6 * fr3;
    /* 8c03428a  mov r10,r5 */
    /* 8c03428c  fmul fr3,fr4 */
    fr4 = fr4 * fr3;
    /* 8c03428e  fmov.s fr4,@r4 */
    wrf32(r4, fr4);
    /* 8c034290  fmov.s fr6,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr6);
    /* 8c034292  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c034294  jsr @r2; 8c034296  mov r10,r4 */
    r4 = r10;
    a.r[0] = r10;
    a.r[1] = r10;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c062e1eu, &a);
    /* 8c034298  add #72,r15 */
    r15 += 72u;
    /* 8c03429a  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c03429c  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c03429e  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c0342a0  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0342a2  rts; 8c0342a4  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
