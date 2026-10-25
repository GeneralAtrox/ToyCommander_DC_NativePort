#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c02c4c8(u32 param_r4, s32 param_r5, u32 param_r6, s32 param_r7, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r7 = (u32)param_r7;
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c02c4c8  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c02c4ca  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c02c4cc  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c02c4ce  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c02c4d0  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c02c4d2  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c02c4d4  add #-36,r15 */
    r15 -= 36u;
    /* 8c02c4d6  mov #8,r0 */
    r0 = 0x8u;
    /* 8c02c4d8  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c02c4da  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c02c4dc  mov #4,r0 */
    r0 = 0x4u;
    /* 8c02c4de  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c02c4e0  mov #16,r0 */
    r0 = 0x10u;
    /* 8c02c4e2  mov.l @(0x8c02c628),r10 */
    r10 = 0x8c0cd33cu;
    /* 8c02c4e4  mov r5,r11 */
    r11 = r5;
    /* 8c02c4e6  mov.l r4,@(24,r15) */
    wr32(r15 + 24u, r4);
    /* 8c02c4e8  mov.l r6,@(20,r15) */
    wr32(r15 + 20u, r6);
    /* 8c02c4ea  mov #-1,r6 */
    r6 = 0xffffffffu;
    /* 8c02c4ec  fmov.s fr6,@(r0,r15) */
    wrf32(r0 + r15, fr6);
    /* 8c02c4ee  mova @(0x8c02c62c),r0 */
    /* 8c02c4f0  mov.l r7,@(28,r15) */
    wr32(r15 + 28u, r7);
    /* 8c02c4f2  mov #0,r7 */
    r7 = 0x0u;
    /* 8c02c4f4  fmov.s fr3,@r15 */
    wrf32(r15, fr3);
    /* 8c02c4f6  fmov.s @r0,fr8 */
    fr8 = rdf32(0x8c02c62cu);
    /* 8c02c4f8  mova @(0x8c02c630),r0 */
    /* 8c02c4fa  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c02c630u);
    /* 8c02c4fc  mov #16,r0 */
    /* 8c02c4fe  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x10u);
    /* 8c02c500  mov #12,r0 */
    r0 = 0xcu;
    /* 8c02c502  fmul fr3,fr2 */
    fr2 = fr2 * fr3;
    /* 8c02c504  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c02c506  mov #4,r0 */
    /* 8c02c508  fmov.s @(r0,r15),fr1 */
    fr1 = rdf32(r15 + 0x4u);
    /* 8c02c50a  mov #8,r0 */
    /* 8c02c50c  fmov.s @(r0,r15),fr6 */
    fr6 = rdf32(r15 + 0x8u);
    /* 8c02c50e  fmov fr2,fr7 */
    /* 8c02c510  fadd fr1,fr7 */
    fr7 = fr2 + fr1;
    /* 8c02c512  fsub fr2,fr6 */
    fr6 = fr6 - fr2;
    /* 8c02c514  fmov fr1,fr5 */
    fr5 = fr1;
    /* 8c02c516  mov #8,r0 */
    /* 8c02c518  mov.l @(0x8c02c634),r3 */
    /* 8c02c51a  mov.l @(16,r10),r5 */
    r5 = rd32(0x8c0cd34cu);
    /* 8c02c51c  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0x8u);
    /* 8c02c51e  jsr @r3; 8c02c520  mov r10,r4 */
    r4 = r10;
    sh4_set_r(10, r10); sh4_set_r(11, r11);
    a.r[0] = 0x8c0cd33cu;
    a.r[1] = r5;
    a.r[2] = 0xffffffffu;
    a.r[3] = 0x0u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    r0 = tc_call(0x8c029308u, &a);
    /* 8c02c522  mov #12,r0 */
    /* 8c02c524  mov.l @(0x8c02c638),r3 */
    r3 = 0x8c0a5a64u;
    /* 8c02c526  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0xcu);
    /* 8c02c528  mov #8,r0 */
    /* 8c02c52a  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x8u);
    /* 8c02c52c  mov #8,r0 */
    r0 = 0x8u;
    /* 8c02c52e  mov.l @(0x8c02c63c),r2 */
    /* 8c02c530  fsub fr3,fr2 */
    fr2 = fr2 - fr3;
    /* 8c02c532  fldi0 fr5 */
    fr5 = 0.0f;
    /* 8c02c534  fldi0 fr6 */
    fr6 = 0.0f;
    /* 8c02c536  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c02c538  mov #16,r0 */
    /* 8c02c53a  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0x10u);
    /* 8c02c53c  jsr @r2; 8c02c53e  mov.l @r3,r4 */
    r4 = rd32(r3);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = 0;
    a.fr[4] = 0;
    r0 = tc_call(0x8c052568u, &a);
    r10 = sh4_r(10); r11 = sh4_r(11);
    /* 8c02c540  mov.l @(0x8c02c640),r9 */
    r9 = 0x8c052e5au;
    /* 8c02c542  cmp/pl r11 */
    t = (s32)r11 > 0;
    /* 8c02c544  mov #0,r12 */
    r12 = 0x0u;
    /* 8c02c546  bf/s 0x8c02c560; 8c02c548  mov.l @(20,r15),r13 */
    r13 = rd32(r15 + 20u);
    if (t) {
        do {
            /* 8c02c54a  jsr @r9; 8c02c54c  mov.l @r13,r4 */
            r4 = rd32(r13);
            sh4_set_r(9, r9); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            r0 = tc_call(r9, &a);
            fr0 = u2f(r0);
            r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c02c54e  fmov.s @r15,fr3 */
            fr3 = rdf32(r15);
            /* 8c02c550  fmov fr0,fr4 */
            fr4 = fr0;
            /* 8c02c552  fcmp/gt fr3,fr4 */
            t = fr4 > fr3;
            /* 8c02c554  bf/s 0x8c02c55a; 8c02c556  add #1,r12 */
            r12 += 1u;
            if (t) {
                /* 8c02c558  fmov.s fr4,@r15 */
                wrf32(r15, fr4);
            }
            /* 8c02c55a  cmp/ge r11,r12 */
            t = (s32)r12 >= (s32)r11;
            /* 8c02c55c  bf/s 0x8c02c54a; 8c02c55e  add #4,r13 */
            r13 += 4u;
        } while (!t);
    }
    /* 8c02c560  mova @(0x8c02c644),r0 */
    /* 8c02c562  mov.l @(0x8c02c634),r3 */
    /* 8c02c564  fmov.s @r0,fr3 */
    /* 8c02c566  mov #16,r0 */
    /* 8c02c568  fmov.s @(r0,r15),fr2 */
    /* 8c02c56a  mov #8,r0 */
    /* 8c02c56c  fmov.s @(r0,r15),fr1 */
    /* 8c02c56e  mova @(0x8c02c62c),r0 */
    /* 8c02c570  fmul fr3,fr2 */
    /* 8c02c572  mov #0,r7 */
    /* 8c02c574  mov #-1,r6 */
    /* 8c02c576  fsub fr2,fr1 */
    /* 8c02c578  fmov.s @r15,fr2 */
    /* 8c02c57a  fsub fr2,fr1 */
    fr1 = (rdf32(r15 + 0x8u) - (rdf32(r15 + 0x10u) * rdf32(0x8c02c644u))) - rdf32(r15);
    /* 8c02c57c  fmov fr1,fr4 */
    fr4 = fr1;
    /* 8c02c57e  fmov.s fr1,@r15 */
    wrf32(r15, fr1);
    /* 8c02c580  fmov.s @r0,fr8 */
    fr8 = rdf32(0x8c02c62cu);
    /* 8c02c582  mov #4,r0 */
    /* 8c02c584  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x4u);
    /* 8c02c586  mov #12,r0 */
    /* 8c02c588  fmov.s @(r0,r15),fr7 */
    fr7 = rdf32(r15 + 0xcu);
    /* 8c02c58a  mov #12,r0 */
    /* 8c02c58c  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0xcu);
    /* 8c02c58e  fadd fr2,fr7 */
    fr7 = fr7 + fr2;
    /* 8c02c590  mov.l @(16,r10),r5 */
    r5 = rd32(r10 + 16u);
    /* 8c02c592  fsub fr3,fr4 */
    fr4 = fr4 - fr3;
    /* 8c02c594  fmov fr2,fr5 */
    fr5 = fr2;
    /* 8c02c596  fmov fr1,fr6 */
    fr6 = fr1;
    /* 8c02c598  jsr @r3; 8c02c59a  mov r10,r4 */
    r4 = r10;
    sh4_set_r(9, r9); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r10;
    a.r[1] = r5;
    a.r[2] = 0xffffffffu;
    a.r[3] = 0x0u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    r0 = tc_call(0x8c029308u, &a);
    /* 8c02c59c  mova @(0x8c02c648),r0 */
    /* 8c02c59e  fmov.s @r15,fr2 */
    /* 8c02c5a0  fmov.s @r0,fr0 */
    /* 8c02c5a2  mov #16,r0 */
    /* 8c02c5a4  fmov.s @(r0,r15),fr3 */
    /* 8c02c5a6  mov #8,r0 */
    /* 8c02c5a8  mov.l @(0x8c02c654),r5 */
    /* 8c02c5aa  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(rdf32(0x8c02c648u), rdf32(r15 + 0x10u), rdf32(r15));
    /* 8c02c5ac  mov.l @(0x8c02c638),r3 */
    r3 = 0x8c0a5a64u;
    /* 8c02c5ae  mov.l @(0x8c02c658),r2 */
    /* 8c02c5b0  fmov fr2,fr0 */
    fr0 = fr2;
    /* 8c02c5b2  fmov.s fr2,@r15 */
    wrf32(r15, fr2);
    /* 8c02c5b4  fmov.s @(r0,r15),fr3 */
    /* 8c02c5b6  mova @(0x8c02c64c),r0 */
    /* 8c02c5b8  fsub fr0,fr3 */
    /* 8c02c5ba  fmov fr3,fr2 */
    fr2 = (rdf32(r15 + 0x8u) - fr0);
    /* 8c02c5bc  fmov fr0,fr3 */
    fr3 = fr0;
    /* 8c02c5be  fmov.s @r0,fr0 */
    fr0 = rdf32(0x8c02c64cu);
    /* 8c02c5c0  mov #32,r0 */
    r0 = 0x20u;
    /* 8c02c5c2  fmac fr0,fr2,fr3 */
    fr3 = sh4_fmac(fr0, fr2, fr3);
    /* 8c02c5c4  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c02c5c6  mova @(0x8c02c650),r0 */
    /* 8c02c5c8  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c02c650u);
    /* 8c02c5ca  mov #4,r0 */
    /* 8c02c5cc  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x4u);
    /* 8c02c5ce  mov #4,r0 */
    r0 = 0x4u;
    /* 8c02c5d0  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c02c5d2  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c02c5d4  jsr @r2; 8c02c5d6  mov.l @r3,r4 */
    r4 = rd32(r3);
    a.r[0] = r4;
    a.r[1] = 0xffff6600u;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.fr[4] = 0;
    r0 = tc_call(0x8c0286eeu, &a);
    /* 8c02c5d8  mov.l @(24,r15),r6 */
    /* 8c02c5da  mov #1,r5 */
    /* 8c02c5dc  mov.l @(20,r15),r0 */
    /* 8c02c5de  mov #0,r4 */
    /* 8c02c5e0  mov.l @r6,r6 */
    /* 8c02c5e2  mov.l @(0x8c02c65c),r3 */
    /* 8c02c5e4  shll2 r6 */
    /* 8c02c5e6  mov.l @(r0,r6),r6 */
    r6 = rd32(rd32(r15 + 20u) + (rd32(rd32(r15 + 24u)) << 2));
    /* 8c02c5e8  mova @(0x8c02c62c),r0 */
    /* 8c02c5ea  fmov.s @r0,fr6 */
    fr6 = rdf32(0x8c02c62cu);
    /* 8c02c5ec  mov #4,r0 */
    /* 8c02c5ee  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x4u);
    /* 8c02c5f0  mov #32,r0 */
    r0 = 0x20u;
    /* 8c02c5f2  jsr @r3; 8c02c5f4  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r0 + r15);
    a.r[0] = 0x0u;
    a.r[1] = 0x1u;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = 0;
    a.fr[4] = 0;
    r0 = tc_call(0x8c052c78u, &a);
    r11 = sh4_r(11);
    /* 8c02c5f6  mov.l @(0x8c02c660),r1 */
    /* 8c02c5f8  mov.l @(28,r15),r2 */
    /* 8c02c5fa  mov.l @r1,r3 */
    /* 8c02c5fc  cmp/eq r2,r3 */
    /* 8c02c5fe  bf 0x8c02c614 */
    if (rd32(0x8c0a5a78u) == rd32(r15 + 28u)) {
        /* 8c02c600  mov.l @(0x8c02c668),r1 */
        /* 8c02c602  mov.l @(0x8c02c664),r0 */
        /* 8c02c604  mov.l @(0x8c02c66c),r4 */
        /* 8c02c606  mov.l r11,@r0 */
        wr32(0x8c0d2220u, r11);
        /* 8c02c608  mov.l @(24,r15),r3 */
        /* 8c02c60a  mov.l r3,@r1 */
        wr32(0x8c0d221cu, rd32(r15 + 24u));
        /* 8c02c60c  mov.l @r4,r0 */
        /* 8c02c60e  mov.w @(0x8c02c624),r3 */
        /* 8c02c610  or r3,r0 */
        /* 8c02c612  mov.l r0,@r4 */
        wr32(0x8c0a5a6cu, (rd32(0x8c0a5a6cu) | 0x400u));
    }
    /* 8c02c614  add #36,r15 */
    r15 += 36u;
    /* 8c02c616  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c02c618  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c02c61a  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c02c61c  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c02c61e  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c02c620  rts; 8c02c622  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
