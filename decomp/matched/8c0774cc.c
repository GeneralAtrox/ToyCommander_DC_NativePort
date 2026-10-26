#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

u32 fn_8c0774cc(void)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, macl = 0, pr = 0, fpul = 0, arg_s0 = 0, arg_s1 = 0, arg_s2 = 0, arg_s3 = 0, arg_s4 = 0, arg_s5 = 0;
    f32 fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)macl; (void)pr; (void)fpul; (void)arg_s0; (void)arg_s1; (void)arg_s2; (void)arg_s3; (void)arg_s4; (void)arg_s5; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c0774cc  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0774ce  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0774d0  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c0774d2  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c0774d4  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c0774d6  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c0774d8  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0774da  mov.w @(0x8c07756a),r0 */
    r0 = 0xffffff28u;
    /* 8c0774dc  add r0,r15 */
    r15 += 0xffffff28u;
    /* 8c0774de  mov.l @(0x8c077570),r2 */
    /* 8c0774e0  mov.l @r2,r3 */
    r3 = rd32(0x8c0fc468u);
    /* 8c0774e2  jsr @r3; 8c0774e4  mov #0,r10 */
    r10 = 0x0u;
    sh4_set_r(10, r10);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.s[0] = rd32(r15);
    a.s[1] = rd32(r15 + 4u);
    a.s[2] = rd32(r15 + 8u);
    a.s[3] = rd32(r15 + 12u);
    a.s[4] = rd32(r15 + 16u);
    a.s[5] = rd32(r15 + 20u);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    r0 = tc_call(r3, &a);
    /* 8c0774e6  fldi1 fr2 */
    fr2 = 1.0f;
    /* 8c0774e8  fadd fr2,fr2 */
    fr2 = fr2 + fr2;
    /* 8c0774ea  mov.l @(0x8c077574),r3 */
    /* 8c0774ec  mov.l r0,@(28,r15) */
    wr32(r15 + 28u, r0);
    /* 8c0774ee  mov #32,r0 */
    r0 = 0x20u;
    /* 8c0774f0  fmov.s @r3,fr3 */
    fr3 = rdf32(0x8c0fcdf8u);
    /* 8c0774f2  mov.l @(0x8c077578),r2 */
    /* 8c0774f4  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c0774f6  fmul fr2,fr3 */
    /* 8c0774f8  fmov.s @r2,fr1 */
    /* 8c0774fa  mova @(0x8c07757c),r0 */
    /* 8c0774fc  fmov.s @r0,fr0 */
    /* 8c0774fe  mov #32,r0 */
    /* 8c077500  mov.l @(0x8c077588),r1 */
    /* 8c077502  fdiv fr3,fr1 */
    /* 8c077504  mov.l @(0x8c077584),r5 */
    /* 8c077506  fadd fr0,fr1 */
    fr1 = (rdf32(0x8c0fc430u) / (fr3 * fr2)) + rdf32(0x8c07757cu);
    /* 8c077508  fmov.s @(r0,r15),fr0 */
    /* 8c07750a  mova @(0x8c077580),r0 */
    /* 8c07750c  fmov.s @r0,fr3 */
    /* 8c07750e  mov #32,r0 */
    /* 8c077510  fmul fr0,fr1 */
    /* 8c077512  fmov fr2,fr0 */
    /* 8c077514  fmac fr0,fr1,fr3 */
    fr3 = sh4_fmac(fr2, (fr1 * rdf32(r15 + 0x20u)), rdf32(0x8c077580u));
    /* 8c077516  fmov.s @(r0,r15),fr1 */
    fr1 = rdf32(r15 + 0x20u);
    /* 8c077518  mov.w @(0x8c07756c),r0 */
    r0 = 0xf4u;
    /* 8c07751a  fdiv fr1,fr3 */
    /* 8c07751c  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc((fr3 / fr1));
    /* 8c07751e  sts fpul,r6 */
    r6 = fpul;
    /* 8c077520  jsr @r1; 8c077522  mov.l @(r0,r15),r4 */
    r4 = rd32(r0 + r15);
    a.r[0] = r4;
    a.r[1] = 0x8c0a2794u;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c06e6f0u, &a);
    r10 = sh4_r(10);
    /* 8c077524  mov r0,r8 */
    r8 = r0;
    /* 8c077526  tst r8,r8 */
    /* 8c077528  bf 0x8c07752e */
    if (r0 != 0) {
        /* 8c07752e  mov.w @(0x8c07756c),r4 */
        /* 8c077530  mov #3,r5 */
        r5 = 0x3u;
        /* 8c077532  add r15,r4 */
        /* 8c077534  add #4,r4 */
        r4 = (r15 + 0xf4u) + 4u;
        /* 8c077536  tst r5,r4 */
        /* 8c077538  bt 0x8c077542 */
        if ((r4 & 0x3u) == 0) {
            /* 8c077542  mov.w @(0x8c07756c),r4 */
            /* 8c077544  add r15,r4 */
            /* 8c077546  add #4,r4 */
            r4 = (r15 + 0xf4u) + 4u;
        } else {
            /* 8c07753a  mov.w @(0x8c07756c),r4 */
            /* 8c07753c  add r15,r4 */
            r4 = 0xf4u + r15;
            /* 8c07753e  bra 0x8c077548; 8c077540  add #8,r4 */
            r4 += 8u;
        }
        /* 8c077548  mov #10,r7 */
        r7 = 0xau;
        do {
            /* 8c07754a  mov r4,r6 */
            /* 8c07754c  add #4,r6 */
            r6 = r4 + 4u;
            /* 8c07754e  mov r6,r2 */
            /* 8c077550  tst r5,r2 */
            /* 8c077552  bt 0x8c077558 */
            if ((r6 & r5) == 0) {
                /* 8c077558  mov r6,r4 */
                r4 = r6;
            } else {
                /* 8c077554  bra 0x8c07755a; 8c077556  add #8,r4 */
                r4 += 8u;
            }
            /* 8c07755a  mov r4,r13 */
            /* 8c07755c  add #-4,r13 */
            r13 = r4 - 4u;
            /* 8c07755e  mov r13,r2 */
            /* 8c077560  tst r5,r2 */
            /* 8c077562  bt 0x8c07758c */
            if ((r13 & r5) == 0) {
                /* 8c07758c  mov r13,r3 */
                r3 = r13;
            } else {
                /* 8c077564  mov r4,r3 */
                r3 = r4;
                /* 8c077566  bra 0x8c07758e; 8c077568  add #-8,r3 */
                r3 -= 8u;
            }
            /* 8c07758e  mov.l @r3,r6 */
            r6 = rd32(r3);
            /* 8c077590  tst r6,r6 */
            /* 8c077592  bt 0x8c0775a6 */
            if (r6 == 0) break;
            /* 8c077594  mov r15,r3 */
            /* 8c077596  mov r10,r2 */
            /* 8c077598  add #36,r3 */
            /* 8c07759a  shll2 r2 */
            /* 8c07759c  add r3,r2 */
            r2 = (r10 << 2) + (r15 + 36u);
            /* 8c07759e  add #1,r10 */
            r10 += 1u;
            /* 8c0775a0  mov.l r6,@r2 */
            wr32(r2, r6);
            /* 8c0775a2  cmp/hs r7,r10 */
            /* 8c0775a4  bf 0x8c07754a */
        } while (r10 < r7);
        /* 8c0775a6  mov.l @(12,r8),r3 */
        r3 = rd32(r8 + 12u);
        /* 8c0775a8  lds r3,fpul */
        fpul = r3;
        /* 8c0775aa  cmp/pz r3 */
        t = (s32)r3 >= 0;
        /* 8c0775ac  bt/s 0x8c0775b8; 8c0775ae  float fpul,fr3 */
        fr3 = (f32)(s32)fpul;
        if (!t) {
            /* 8c0775b0  mov.l @(0x8c077654),r2 */
            /* 8c0775b2  lds r2,fpul */
            /* 8c0775b4  fsts fpul,fr2 */
            /* 8c0775b6  fadd fr2,fr3 */
            fr3 = fr3 + u2f(0x4f800000u);
        }
        /* 8c0775b8  mov.l @(0x8c077658),r1 */
        /* 8c0775ba  mova @(0x8c07765c),r0 */
        /* 8c0775bc  fldi1 fr1 */
        fr1 = 1.0f;
        /* 8c0775be  fadd fr1,fr1 */
        fr1 = fr1 + fr1;
        /* 8c0775c0  fmov.s @r1,fr4 */
        fr4 = rdf32(0x8c0fcdf8u);
        /* 8c0775c2  mov #1,r12 */
        r12 = 0x1u;
        /* 8c0775c4  fmov.s @r0,fr2 */
        fr2 = rdf32(0x8c07765cu);
        /* 8c0775c6  mov #0,r7 */
        r7 = 0x0u;
        /* 8c0775c8  fmov fr4,fr0 */
        /* 8c0775ca  fmac fr0,fr3,fr2 */
        fr2 = sh4_fmac(fr4, fr3, fr2);
        /* 8c0775cc  fmov fr4,fr3 */
        /* 8c0775ce  fmul fr1,fr3 */
        fr3 = fr4 * fr1;
        /* 8c0775d0  mov.l @(0x8c077668),r2 */
        /* 8c0775d2  mov.l @(0x8c077664),r9 */
        r9 = 0xff7b7bdbu;
        /* 8c0775d4  mov.l @(0x8c077660),r5 */
        r5 = 0x8c0a2790u;
        /* 8c0775d6  fdiv fr3,fr2 */
        /* 8c0775d8  ftrc fr2,fpul */
        fpul = (u32)sh4_ftrc((fr2 / fr3));
        /* 8c0775da  sts fpul,r3 */
        /* 8c0775dc  add #2,r3 */
        /* 8c0775de  mov.l r3,@r15 */
        wr32(r15, (fpul + 2u));
        /* 8c0775e0  mov.l @(8,r8),r4 */
        r4 = rd32(r8 + 8u);
        /* 8c0775e2  mov.l @(0x8c07766c),r3 */
        /* 8c0775e4  cmp/hi r12,r4 */
        /* 8c0775e6  movt r6 */
        /* 8c0775e8  add r4,r6 */
        r6 = (u32)((r4 > 0x1u)) + r4;
        /* 8c0775ea  mov r15,r4 */
        r4 = r15;
        /* 8c0775ec  mov.l r2,@-r15 */
        r15 -= 4u;
        wr32(r15, 0xffcfcf27u);
        /* 8c0775ee  add #76,r4 */
        r4 += 76u;
        /* 8c0775f0  mov.l r9,@-r15 */
        r15 -= 4u;
        wr32(r15, 0xff7b7bdbu);
        /* 8c0775f2  add #2,r6 */
        r6 += 2u;
        /* 8c0775f4  mov.l r5,@-r15 */
        r15 -= 4u;
        wr32(r15, 0x8c0a2790u);
        /* 8c0775f6  jsr @r3; 8c0775f8  mov.l @(12,r15),r5 */
        r5 = rd32(r15 + 12u);
        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
        arg_s0 = rd32(r15);
        arg_s1 = rd32(r15 + 4u);
        arg_s2 = rd32(r15 + 8u);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = 0x0u;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = arg_s0;
        a.s[1] = arg_s1;
        a.s[2] = arg_s2;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c07a718u, &a);
        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12);
        /* 8c0775fa  mov.l @(8,r8),r3 */
        r3 = rd32(r8 + 8u);
        /* 8c0775fc  mov.w @(0x8c077652),r11 */
        r11 = 0xffffff57u;
        /* 8c0775fe  cmp/hi r12,r3 */
        t = r3 > r12;
        /* 8c077600  bf/s 0x8c077678; 8c077602  add #12,r15 */
        r15 += 12u;
        if (!t) {
            /* 8c077678  mov.l @(4,r8),r6 */
            /* 8c07767a  mov r15,r4 */
            /* 8c07767c  mov.l @(0x8c077754),r7 */
            /* 8c07767e  mov #2,r5 */
            /* 8c077680  mov.l @r6,r6 */
            r6 = rd32(rd32(r8 + 4u));
            /* 8c077682  add #76,r4 */
            r4 = r15 + 76u;
            /* 8c077684  mov.l r11,@-r15 */
            r15 -= 4u;
            wr32(r15, r11);
            /* 8c077686  mov.l r9,@-r15 */
            r15 -= 4u;
            wr32(r15, r9);
            /* 8c077688  mov.l r6,@-r15 */
            r15 -= 4u;
            wr32(r15, r6);
            /* 8c07768a  mov.l r7,@-r15 */
            r15 -= 4u;
            wr32(r15, 0x20000040u);
            /* 8c07768c  mov #0,r7 */
            r7 = 0x0u;
            /* 8c07768e  mov.l r5,@-r15 */
            r15 -= 4u;
            wr32(r15, 0x2u);
            /* 8c077690  mov r7,r6 */
            /* 8c077692  mov.l @(20,r15),r3 */
            r3 = rd32(r15 + 20u);
            /* 8c077694  mov.l r3,@-r15 */
            r15 -= 4u;
            wr32(r15, r3);
            /* 8c077696  mov.l @(0x8c077758),r3 */
            /* 8c077698  jsr @r3; 8c07769a  mov #1,r5 */
            r5 = 0x1u;
            sh4_set_r(11, r11);
            arg_s0 = rd32(r15);
            arg_s1 = rd32(r15 + 4u);
            arg_s2 = rd32(r15 + 8u);
            arg_s3 = rd32(r15 + 12u);
            arg_s4 = rd32(r15 + 16u);
            arg_s5 = rd32(r15 + 20u);
            a.r[0] = r4;
            a.r[1] = 0x1u;
            a.r[2] = 0x0u;
            a.r[3] = 0x0u;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.s[0] = arg_s0;
            a.s[1] = arg_s1;
            a.s[2] = arg_s2;
            a.s[3] = arg_s3;
            a.s[4] = arg_s4;
            a.s[5] = arg_s5;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c07a4c8u, &a);
            r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
            /* 8c07769c  add #24,r15 */
            r15 += 24u;
        } else {
            /* 8c077604  mov.l @(8,r8),r3 */
            r3 = rd32(r8 + 8u);
            /* 8c077606  mov #0,r13 */
            r13 = 0x0u;
            /* 8c077608  mov r13,r2 */
            /* 8c07760a  cmp/hs r3,r2 */
            /* 8c07760c  bt 0x8c07769e */
            if (0x0u < r3) {
                do {
                    /* 8c07760e  mov r13,r0 */
                    /* 8c077610  nop */
                    /* 8c077612  mov.l @(4,r8),r3 */
                    r3 = rd32(r8 + 4u);
                    /* 8c077614  shll2 r0 */
                    r0 = r13 << 2;
                    /* 8c077616  mov r15,r4 */
                    r4 = r15;
                    /* 8c077618  mov r12,r6 */
                    /* 8c07761a  mov.l @(r0,r3),r2 */
                    r2 = rd32(r0 + r3);
                    /* 8c07761c  mov r10,r5 */
                    /* 8c07761e  mov.l @(0x8c077670),r3 */
                    /* 8c077620  mov r13,r7 */
                    /* 8c077622  mov.l r2,@(8,r15) */
                    wr32(r15 + 8u, r2);
                    /* 8c077624  add r13,r5 */
                    r5 = r10 + r13;
                    /* 8c077626  mov.l r3,@(4,r15) */
                    wr32(r15 + 4u, 0x20000040u);
                    /* 8c077628  add #1,r7 */
                    r7 = r13 + 1u;
                    /* 8c07762a  mov.l r11,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r11);
                    /* 8c07762c  add #1,r5 */
                    r5 += 1u;
                    /* 8c07762e  mov.l r9,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r9);
                    /* 8c077630  add #76,r4 */
                    r4 += 76u;
                    /* 8c077632  mov.l r2,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r2);
                    /* 8c077634  mov.l @(16,r15),r3 */
                    r3 = rd32(r15 + 16u);
                    /* 8c077636  mov.l r3,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r3);
                    /* 8c077638  mov.l r6,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r12);
                    /* 8c07763a  mov.l @(20,r15),r3 */
                    r3 = rd32(r15 + 20u);
                    /* 8c07763c  mov.l r3,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r3);
                    /* 8c07763e  mov.l @(0x8c077674),r3 */
                    /* 8c077640  jsr @r3; 8c077642  mov #0,r6 */
                    r6 = 0x0u;
                    sh4_set_r(11, r11); sh4_set_r(13, r13);
                    arg_s0 = rd32(r15);
                    arg_s1 = rd32(r15 + 4u);
                    arg_s2 = rd32(r15 + 8u);
                    arg_s3 = rd32(r15 + 12u);
                    arg_s4 = rd32(r15 + 16u);
                    arg_s5 = rd32(r15 + 20u);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = 0x0u;
                    a.r[3] = r7;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.s[0] = arg_s0;
                    a.s[1] = arg_s1;
                    a.s[2] = arg_s2;
                    a.s[3] = arg_s3;
                    a.s[4] = arg_s4;
                    a.s[5] = arg_s5;
                    a.rlo[0] = 0;
                    a.rlo[1] = 0;
                    r0 = tc_call(0x8c07a4c8u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c077644  mov.l @(8,r8),r2 */
                    r2 = rd32(r8 + 8u);
                    /* 8c077646  add #1,r13 */
                    r13 += 1u;
                    /* 8c077648  cmp/hs r2,r13 */
                    t = r13 >= r2;
                    /* 8c07764a  bf/s 0x8c07760e; 8c07764c  add #24,r15 */
                    r15 += 24u;
                } while (!t);
                /* 8c07764e  bra 0x8c07769e; 8c077650  nop */
            }
        }
        /* 8c07769e  mov.l @r15,r1 */
        r1 = rd32(r15);
        /* 8c0776a0  mov r10,r0 */
        r0 = r10;
        /* 8c0776a2  nop */
        /* 8c0776a4  mov.l @(0x8c07775c),r2 */
        /* 8c0776a6  jsr @r2; 8c0776a8  nop */
        sh4_set_r(11, r11); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.rlo[0] = r0;
        a.rlo[1] = r1;
        r0 = tc_call(0x8c067d18u, &a);
        r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
        /* 8c0776aa  mov r10,r3 */
        /* 8c0776ac  add #-1,r3 */
        r3 = r10 - 1u;
        /* 8c0776ae  mov r3,r1 */
        r1 = r3;
        /* 8c0776b0  mov.l r0,@(4,r15) */
        wr32(r15 + 4u, r0);
        /* 8c0776b2  mov.l r3,@(20,r15) */
        wr32(r15 + 20u, r3);
        /* 8c0776b4  mov #0,r13 */
        r13 = 0x0u;
        /* 8c0776b6  mov.l @(4,r15),r2 */
        r2 = rd32(r15 + 4u);
        /* 8c0776b8  mov r13,r3 */
        /* 8c0776ba  mov.l @r15,r0 */
        r0 = rd32(r15);
        /* 8c0776bc  cmp/hs r10,r3 */
        t = 0x0u >= r10;
        /* 8c0776be  mul.l r2,r1 */
        /* 8c0776c0  sts macl,r2 */
        r2 = (r1 * r2);
        /* 8c0776c2  sub r2,r0 */
        r0 -= r2;
        /* 8c0776c4  mov.l r0,@(16,r15) */
        wr32(r15 + 16u, r0);
        /* 8c0776c6  bt 0x8c0777a6 */
        if (!t) {
            do {
                /* 8c0776c8  mov.l @(0x8c077760),r1 */
                /* 8c0776ca  mov.l r1,@r15 */
                wr32(r15, 0xa0000040u);
                /* 8c0776cc  mov.l @(20,r15),r3 */
                /* 8c0776ce  cmp/eq r3,r13 */
                /* 8c0776d0  bf 0x8c077712 */
                if (r13 != rd32(r15 + 20u)) {
                    /* 8c077712  mov r15,r3 */
                    /* 8c077714  mov #116,r0 */
                    /* 8c077716  mov r13,r2 */
                    /* 8c077718  shll2 r2 */
                    r2 = r13 << 2;
                    /* 8c07771a  add #36,r3 */
                    r3 = r15 + 36u;
                    /* 8c07771c  add r3,r2 */
                    r2 += r3;
                    /* 8c07771e  tst r13,r13 */
                    t = r13 == 0;
                    /* 8c077720  mov.l r2,@(12,r15) */
                    wr32(r15 + 12u, r2);
                    /* 8c077722  mov.l @(r0,r15),r1 */
                    /* 8c077724  add #-1,r1 */
                    r1 = rd32(r15 + 0x74u) - 1u;
                    /* 8c077726  bf/s 0x8c07776c; 8c077728  mov.l r1,@(8,r15) */
                    wr32(r15 + 8u, r1);
                    if (!t) {
                        /* 8c07776c  mov.l @r2,r3 */
                        r3 = rd32(r2);
                        /* 8c07776e  mov r15,r4 */
                        /* 8c077770  mov r13,r5 */
                        /* 8c077772  add #1,r5 */
                        r5 = r13 + 1u;
                        /* 8c077774  mov.l r3,@(24,r15) */
                        wr32(r15 + 24u, r3);
                        /* 8c077776  add #76,r4 */
                        r4 = r15 + 76u;
                        /* 8c077778  mov.l r12,@(12,r15) */
                        wr32(r15 + 12u, r12);
                        /* 8c07777a  mov.l @(4,r15),r7 */
                        r7 = rd32(r15 + 4u);
                        /* 8c07777c  mov.l r1,@(8,r15) */
                        wr32(r15 + 8u, r1);
                        /* 8c07777e  mov.l @(4,r15),r6 */
                        r6 = rd32(r15 + 4u);
                        /* 8c077780  mov.l r11,@-r15 */
                        r15 -= 4u;
                        wr32(r15, r11);
                        /* 8c077782  mov.l r9,@-r15 */
                        r15 -= 4u;
                        wr32(r15, r9);
                        /* 8c077784  mov.l @(32,r15),r3 */
                        r3 = rd32(r15 + 32u);
                        /* 8c077786  mul.l r6,r13 */
                        macl = r13 * r6;
                        /* 8c077788  mov.l r3,@-r15 */
                        r15 -= 4u;
                        wr32(r15, r3);
                        /* 8c07778a  mov.l @(12,r15),r1 */
                        r1 = rd32(r15 + 12u);
                        /* 8c07778c  mov.l r1,@-r15 */
                        r15 -= 4u;
                        wr32(r15, r1);
                        /* 8c07778e  mov.l @(28,r15),r3 */
                        r3 = rd32(r15 + 28u);
                        /* 8c077790  sts macl,r6 */
                        r6 = macl;
                        /* 8c077792  mov.l r3,@-r15 */
                        r15 -= 4u;
                        wr32(r15, r3);
                        /* 8c077794  mov.l r7,@-r15 */
                        r15 -= 4u;
                        wr32(r15, r7);
                        /* 8c077796  mov.l @(32,r15),r7 */
                        r7 = rd32(r15 + 32u);
                    } else {
                        /* 8c07772a  mov.l @(0x8c077768),r0 */
                        /* 8c07772c  mov r13,r5 */
                        /* 8c07772e  mov.l r11,@-r15 */
                        r15 -= 4u;
                        wr32(r15, r11);
                        /* 8c077730  add #1,r5 */
                        r5 = r13 + 1u;
                        /* 8c077732  mov.l r0,@-r15 */
                        r15 -= 4u;
                        wr32(r15, 0xffc70000u);
                        /* 8c077734  mov r1,r7 */
                        r7 = r1;
                        /* 8c077736  mov.l @(20,r15),r3 */
                        /* 8c077738  mov.l @r3,r2 */
                        r2 = rd32(rd32(r15 + 20u));
                        /* 8c07773a  mov.l r2,@-r15 */
                        r15 -= 4u;
                        wr32(r15, r2);
                        /* 8c07773c  mov.l @(12,r15),r0 */
                        r0 = rd32(r15 + 12u);
                        /* 8c07773e  mov.l r0,@-r15 */
                        r15 -= 4u;
                        wr32(r15, r0);
                        /* 8c077740  mov.l r12,@-r15 */
                        r15 -= 4u;
                        wr32(r15, r12);
                        /* 8c077742  mov.l @(24,r15),r3 */
                        r3 = rd32(r15 + 24u);
                        /* 8c077744  mov.l r3,@-r15 */
                        r15 -= 4u;
                        wr32(r15, r3);
                        /* 8c077746  mov.l @(28,r15),r6 */
                        r6 = rd32(r15 + 28u);
                        /* 8c077748  mov r15,r4 */
                        r4 = r15;
                        /* 8c07774a  mul.l r6,r13 */
                        /* 8c07774c  sts macl,r6 */
                        r6 = (r13 * r6);
                        /* 8c07774e  bra 0x8c077798; 8c077750  add #100,r4 */
                        r4 += 100u;
                    }
                    /* 8c077798  mov.l @(0x8c07787c),r3 */
                    /* 8c07779a  jsr @r3; 8c07779c  nop */
                    sh4_set_r(13, r13);
                    arg_s0 = rd32(r15);
                    arg_s1 = rd32(r15 + 4u);
                    arg_s2 = rd32(r15 + 8u);
                    arg_s3 = rd32(r15 + 12u);
                    arg_s4 = rd32(r15 + 16u);
                    arg_s5 = rd32(r15 + 20u);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.s[0] = arg_s0;
                    a.s[1] = arg_s1;
                    a.s[2] = arg_s2;
                    a.s[3] = arg_s3;
                    a.s[4] = arg_s4;
                    a.s[5] = arg_s5;
                    a.rlo[0] = 0;
                    a.rlo[1] = 0;
                    r0 = tc_call(0x8c07989cu, &a);
                    r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c07779e  add #24,r15 */
                    r15 += 24u;
                } else {
                    /* 8c0776d2  mov r15,r3 */
                    /* 8c0776d4  mov r13,r1 */
                    /* 8c0776d6  add #36,r3 */
                    /* 8c0776d8  mov r15,r4 */
                    /* 8c0776da  shll2 r1 */
                    /* 8c0776dc  mov r13,r5 */
                    /* 8c0776de  add r3,r1 */
                    /* 8c0776e0  mov.l @r1,r2 */
                    r2 = rd32(((r13 << 2) + (r15 + 36u)));
                    /* 8c0776e2  mov #116,r0 */
                    /* 8c0776e4  add #1,r5 */
                    r5 = r13 + 1u;
                    /* 8c0776e6  mov.l r2,@(12,r15) */
                    wr32(r15 + 12u, r2);
                    /* 8c0776e8  add #76,r4 */
                    r4 = r15 + 76u;
                    /* 8c0776ea  mov.l r12,@(8,r15) */
                    wr32(r15 + 8u, r12);
                    /* 8c0776ec  mov.l @(4,r15),r6 */
                    r6 = rd32(r15 + 4u);
                    /* 8c0776ee  mov.l @(r0,r15),r7 */
                    r7 = rd32(r15 + 0x74u);
                    /* 8c0776f0  mov.l r11,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r11);
                    /* 8c0776f2  mov.l r9,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r9);
                    /* 8c0776f4  add #-1,r7 */
                    r7 -= 1u;
                    /* 8c0776f6  mov.l @(20,r15),r2 */
                    r2 = rd32(r15 + 20u);
                    /* 8c0776f8  mul.l r6,r13 */
                    macl = r13 * r6;
                    /* 8c0776fa  mov.l r2,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r2);
                    /* 8c0776fc  mov.l @(12,r15),r1 */
                    r1 = rd32(r15 + 12u);
                    /* 8c0776fe  mov.l r1,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r1);
                    /* 8c077700  mov.l @(24,r15),r2 */
                    r2 = rd32(r15 + 24u);
                    /* 8c077702  sts macl,r6 */
                    r6 = macl;
                    /* 8c077704  mov.l r2,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r2);
                    /* 8c077706  mov.l @(36,r15),r1 */
                    r1 = rd32(r15 + 36u);
                    /* 8c077708  mov.l @(0x8c077764),r2 */
                    /* 8c07770a  jsr @r2; 8c07770c  mov.l r1,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r1);
                    sh4_set_r(13, r13);
                    arg_s0 = rd32(r15);
                    arg_s1 = rd32(r15 + 4u);
                    arg_s2 = rd32(r15 + 8u);
                    arg_s3 = rd32(r15 + 12u);
                    arg_s4 = rd32(r15 + 16u);
                    arg_s5 = rd32(r15 + 20u);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.s[0] = arg_s0;
                    a.s[1] = arg_s1;
                    a.s[2] = arg_s2;
                    a.s[3] = arg_s3;
                    a.s[4] = arg_s4;
                    a.s[5] = arg_s5;
                    a.rlo[0] = 0;
                    a.rlo[1] = 0;
                    r0 = tc_call(0x8c07989cu, &a);
                    r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c07770e  bra 0x8c0777a0; 8c077710  add #24,r15 */
                    r15 += 24u;
                }
                /* 8c0777a0  add #1,r13 */
                r13 += 1u;
                /* 8c0777a2  cmp/hs r10,r13 */
                /* 8c0777a4  bf 0x8c0776c8 */
            } while (r13 < r10);
        }
        /* 8c0777a6  mova @(0x8c077880),r0 */
        /* 8c0777a8  mov.l @(0x8c077884),r3 */
        /* 8c0777aa  fmov.s @r0,fr5 */
        fr5 = rdf32(0x8c077880u);
        /* 8c0777ac  mov r15,r4 */
        r4 = r15;
        /* 8c0777ae  fmov fr5,fr4 */
        fr4 = fr5;
        /* 8c0777b0  jsr @r3; 8c0777b2  add #76,r4 */
        r4 += 76u;
        sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c07c964u, &a);
        /* 8c0777b4  mov r15,r5 */
        /* 8c0777b6  mov.l @(0x8c077888),r4 */
        /* 8c0777b8  mov #124,r0 */
        /* 8c0777ba  mov.l @(0x8c07788c),r3 */
        /* 8c0777bc  add #76,r5 */
        /* 8c0777be  mov.l r4,@(r0,r5) */
        wr32((r15 + 76u) + 0x7cu, 0x8c077446u);
        /* 8c0777c0  mov r15,r4 */
        r4 = r15;
        /* 8c0777c2  mov #1,r5 */
        /* 8c0777c4  jsr @r3; 8c0777c6  add #76,r4 */
        r4 += 76u;
        a.r[0] = r4;
        a.r[1] = 0x1u;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c076ac2u, &a);
        r10 = sh4_r(10);
        /* 8c0777c8  mov r15,r4 */
        r4 = r15;
        /* 8c0777ca  mov #1,r5 */
        r5 = 0x1u;
        /* 8c0777cc  mov r10,r6 */
        r6 = r10;
        /* 8c0777ce  bsr 0x8c077a96; 8c0777d0  add #76,r4 */
        r4 += 76u;
        a.r[0] = r4;
        a.r[1] = 0x1u;
        a.r[2] = r10;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c077a96u, &a);
        /* 8c0777d2  mov.l @(28,r15),r3 */
        /* 8c0777d4  tst r3,r3 */
        /* 8c0777d6  bt 0x8c0777e0 */
        if (rd32(r15 + 28u) != 0) {
            /* 8c0777d8  mov.l @(0x8c077890),r2 */
            /* 8c0777da  mov.l @r2,r3 */
            r3 = rd32(0x8c0fc464u);
            /* 8c0777dc  jsr @r3; 8c0777de  nop */
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            a.s[1] = rd32(r15 + 4u);
            a.s[2] = rd32(r15 + 8u);
            a.s[3] = rd32(r15 + 12u);
            a.s[4] = rd32(r15 + 16u);
            a.s[5] = rd32(r15 + 20u);
            a.rlo[0] = r0;
            a.rlo[1] = r1;
            r0 = tc_call(r3, &a);
        }
        /* 8c0777e0  mov r15,r4 */
        r4 = r15;
        /* 8c0777e2  bsr 0x8c077c30; 8c0777e4  add #76,r4 */
        r4 += 76u;
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c077c30u, &a);
        /* 8c0777e6  mov r15,r4 */
        r4 = r15;
        /* 8c0777e8  mov #1,r5 */
        r5 = 0x1u;
        /* 8c0777ea  bsr 0x8c077ab2; 8c0777ec  add #76,r4 */
        r4 += 76u;
        a.r[0] = r4;
        a.r[1] = 0x1u;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c077ab2u, &a);
        r10 = sh4_r(10);
        /* 8c0777ee  mov #1,r3 */
        /* 8c0777f0  mov r0,r13 */
        r13 = r0;
        /* 8c0777f2  cmp/ge r3,r13 */
        /* 8c0777f4  bf 0x8c0777fa */
        /* 8c0777f6  cmp/gt r10,r13 */
        /* 8c0777f8  bf 0x8c0777fc */
        if ((s32)r0 < (s32)0x1u || (s32)r13 > (s32)r10) {
            /* 8c0777fa  mov r10,r13 */
            r13 = r10;
        }
        /* 8c0777fc  mov.l @(0x8c077894),r3 */
        /* 8c0777fe  mov r15,r4 */
        r4 = r15;
        /* 8c077800  jsr @r3; 8c077802  add #76,r4 */
        r4 += 76u;
        sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c07abe0u, &a);
        r8 = sh4_r(8);
        /* 8c077804  mov.l @(28,r15),r2 */
        /* 8c077806  tst r2,r2 */
        /* 8c077808  bt 0x8c077812 */
        if (rd32(r15 + 28u) != 0) {
            /* 8c07780a  mov.l @(0x8c077898),r2 */
            /* 8c07780c  mov.l @r2,r3 */
            r3 = rd32(0x8c0fc460u);
            /* 8c07780e  jsr @r3; 8c077810  nop */
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            a.s[1] = rd32(r15 + 4u);
            a.s[2] = rd32(r15 + 8u);
            a.s[3] = rd32(r15 + 12u);
            a.s[4] = rd32(r15 + 16u);
            a.s[5] = rd32(r15 + 20u);
            a.rlo[0] = r0;
            a.rlo[1] = r1;
            r0 = tc_call(r3, &a);
            r8 = sh4_r(8);
        }
        /* 8c077812  mov.l @(0x8c07789c),r3 */
        /* 8c077814  jsr @r3; 8c077816  mov r8,r4 */
        r4 = r8;
        a.r[0] = r8;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c06e926u, &a);
        r13 = sh4_r(13);
        /* 8c077818  mov r13,r0 */
        r0 = r13;
        /* 8c07781a  nop */
    } else {
        /* 8c07752a  bra 0x8c07781c; 8c07752c  mov #0,r0 */
        r0 = 0x0u;
    }
    /* 8c07781c  mov.w @(0x8c077878),r1 */
    /* 8c07781e  add r1,r15 */
    r15 += 0xd8u;
    /* 8c077820  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c077822  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c077824  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c077826  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c077828  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c07782a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c07782c  rts; 8c07782e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
