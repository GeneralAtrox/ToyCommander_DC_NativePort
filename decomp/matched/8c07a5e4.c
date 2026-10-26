#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c07a5e4(s32 param_r4, f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c07a5e4  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c07a5e6  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c07a5e8  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c07a5ea  add #-8,r15 */
    r15 -= 8u;
    /* 8c07a5ec  mov r4,r13 */
    r13 = r4;
    /* 8c07a5ee  mov #4,r0 */
    r0 = 0x4u;
    /* 8c07a5f0  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c07a5f2  mova @(0x8c07a704),r0 */
    /* 8c07a5f4  mov.l @(0x8c07a700),r4 */
    /* 8c07a5f6  fmov.s fr5,@r15 */
    wrf32(r15, fr5);
    /* 8c07a5f8  mov.l @(36,r13),r3 */
    r3 = rd32(r13 + 36u);
    /* 8c07a5fa  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c07a704u);
    /* 8c07a5fc  lds r3,fpul */
    fpul = r3;
    /* 8c07a5fe  mov.w @(0x8c07a6fa),r0 */
    /* 8c07a600  fldi1 fr5 */
    fr5 = 1.0f;
    /* 8c07a602  fadd fr5,fr5 */
    fr5 = fr5 + fr5;
    /* 8c07a604  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    /* 8c07a606  fmov.s @(r0,r4),fr0 */
    fr0 = rdf32(0x8c0fcdf8u);
    /* 8c07a608  fmov fr4,fr2 */
    fr2 = fr4;
    /* 8c07a60a  mov #76,r0 */
    r0 = 0x4cu;
    /* 8c07a60c  fmul fr0,fr3 */
    /* 8c07a60e  fmov fr5,fr0 */
    /* 8c07a610  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr5, (fr3 * fr0), fr2);
    /* 8c07a612  fmov.s fr2,@(r0,r13) */
    wrf32(r0 + r13, fr2);
    /* 8c07a614  mov.l @(40,r13),r3 */
    /* 8c07a616  mov.w @(0x8c07a6fc),r0 */
    /* 8c07a618  lds r3,fpul */
    fpul = rd32(r13 + 40u);
    /* 8c07a61a  fmov.s @(r0,r4),fr0 */
    fr0 = rdf32(0x8c0fcdfcu);
    /* 8c07a61c  mov #80,r0 */
    r0 = 0x50u;
    /* 8c07a61e  mov.l @(0x8c07a708),r4 */
    r4 = 0x8c0fc430u;
    /* 8c07a620  float fpul,fr3 */
    /* 8c07a622  fmul fr0,fr3 */
    /* 8c07a624  fmov fr5,fr0 */
    /* 8c07a626  fmac fr0,fr3,fr4 */
    fr4 = sh4_fmac(fr5, (((f32)(s32)fpul) * fr0), fr4);
    /* 8c07a628  fmov.s fr4,@(r0,r13) */
    wrf32(r0 + r13, fr4);
    /* 8c07a62a  mova @(0x8c07a70c),r0 */
    /* 8c07a62c  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c07a70cu);
    /* 8c07a62e  mov #4,r0 */
    /* 8c07a630  fmov.s @(r0,r15),fr3 */
    /* 8c07a632  fcmp/eq fr4,fr3 */
    /* 8c07a634  bf 0x8c07a64a */
    if (rdf32(r15 + 0x4u) == fr4) {
        /* 8c07a636  mova @(0x8c07a710),r0 */
        /* 8c07a638  fmov.s @r4,fr2 */
        fr2 = rdf32(r4);
        /* 8c07a63a  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c07a710u);
        /* 8c07a63c  mov #76,r0 */
        /* 8c07a63e  fmov.s @(r0,r13),fr1 */
        fr1 = rdf32(r13 + 0x4cu);
        /* 8c07a640  mov #4,r0 */
        r0 = 0x4u;
        /* 8c07a642  fmul fr3,fr2 */
        /* 8c07a644  fmul fr3,fr1 */
        /* 8c07a646  fsub fr1,fr2 */
        fr2 = (fr2 * fr3) - (fr1 * fr3);
        /* 8c07a648  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
    }
    /* 8c07a64a  fmov.s @r15,fr3 */
    /* 8c07a64c  fcmp/eq fr4,fr3 */
    /* 8c07a64e  bf 0x8c07a664 */
    if (rdf32(r15) == fr4) {
        /* 8c07a650  mova @(0x8c07a710),r0 */
        /* 8c07a652  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c07a710u);
        /* 8c07a654  mov #4,r0 */
        /* 8c07a656  fmov.s @(r0,r4),fr2 */
        /* 8c07a658  mov #80,r0 */
        /* 8c07a65a  fmov.s @(r0,r13),fr1 */
        /* 8c07a65c  fmul fr3,fr2 */
        /* 8c07a65e  fmul fr3,fr1 */
        /* 8c07a660  fsub fr1,fr2 */
        fr2 = (rdf32(r4 + 0x4u) * fr3) - (rdf32(r13 + 0x50u) * fr3);
        /* 8c07a662  fmov.s fr2,@r15 */
        wrf32(r15, fr2);
    }
    /* 8c07a664  mova @(0x8c07a710),r0 */
    /* 8c07a666  mov.l @(0x8c07a714),r12 */
    r12 = 0x8c068140u;
    /* 8c07a668  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c07a710u);
    /* 8c07a66a  mov #4,r0 */
    /* 8c07a66c  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0x4u);
    /* 8c07a66e  mov #92,r0 */
    /* 8c07a670  mov.l @(r0,r13),r0 */
    /* 8c07a672  tst #0x08,r0 */
    t = (rd32(r13 + 0x5cu) & 0x08u) == 0;
    /* 8c07a674  bt/s 0x8c07a692; 8c07a676  fadd fr3,fr4 */
    fr4 = fr4 + fr3;
    if (!t) {
        /* 8c07a678  jsr @r12; 8c07a67a  nop */
        sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        r0 = tc_call(r12, &a);
        fr0 = u2f(r0);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c07a67c  mov #68,r0 */
        r0 = 0x44u;
        /* 8c07a67e  fmov.s fr0,@(r0,r13) */
        wrf32(r0 + r13, fr0);
        /* 8c07a680  mov #76,r0 */
        /* 8c07a682  fmov.s @(r0,r13),fr3 */
        /* 8c07a684  mov #4,r0 */
        /* 8c07a686  fmov.s @(r0,r15),fr2 */
        /* 8c07a688  fsub fr3,fr2 */
        /* 8c07a68a  fldi1 fr3 */
        /* 8c07a68c  fadd fr3,fr2 */
        fr2 = (rdf32(r15 + 0x4u) - rdf32(r13 + 0x4cu)) + (1.0f);
        /* 8c07a68e  bra 0x8c07a6ac; 8c07a690  mov #60,r0 */
        r0 = 0x3cu;
    } else {
        /* 8c07a692  jsr @r12; 8c07a694  nop */
        sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        r0 = tc_call(r12, &a);
        fr0 = u2f(r0);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c07a696  mov #60,r0 */
        r0 = 0x3cu;
        /* 8c07a698  fmov.s fr0,@(r0,r13) */
        wrf32(r0 + r13, fr0);
        /* 8c07a69a  mov #76,r0 */
        /* 8c07a69c  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0x4cu);
        /* 8c07a69e  mov #4,r0 */
        /* 8c07a6a0  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0x4u);
        /* 8c07a6a2  mov #68,r0 */
        r0 = 0x44u;
        /* 8c07a6a4  fadd fr3,fr2 */
        /* 8c07a6a6  fldi1 fr3 */
        /* 8c07a6a8  fneg fr3 */
        /* 8c07a6aa  fadd fr3,fr2 */
        fr2 = (fr2 + fr3) + (-(1.0f));
    }
    /* 8c07a6ac  fmov.s fr2,@(r0,r13) */
    wrf32(r0 + r13, fr2);
    /* 8c07a6ae  mova @(0x8c07a710),r0 */
    /* 8c07a6b0  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c07a710u);
    /* 8c07a6b2  mov #92,r0 */
    /* 8c07a6b4  mov.l @(r0,r13),r0 */
    r0 = rd32(r13 + 0x5cu);
    /* 8c07a6b6  fmov.s @r15,fr4 */
    fr4 = rdf32(r15);
    /* 8c07a6b8  tst #0x20,r0 */
    t = (r0 & 0x20u) == 0;
    /* 8c07a6ba  bt/s 0x8c07a6d6; 8c07a6bc  fadd fr3,fr4 */
    fr4 = fr4 + fr3;
    if (!t) {
        /* 8c07a6be  jsr @r12; 8c07a6c0  nop */
        a.r[0] = 0;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        r0 = tc_call(r12, &a);
        fr0 = u2f(r0);
        r13 = sh4_r(13);
        /* 8c07a6c2  mov #72,r0 */
        r0 = 0x48u;
        /* 8c07a6c4  fmov.s fr0,@(r0,r13) */
        wrf32(r0 + r13, fr0);
        /* 8c07a6c6  mov #80,r0 */
        /* 8c07a6c8  fmov.s @r15,fr2 */
        /* 8c07a6ca  fmov.s @(r0,r13),fr3 */
        /* 8c07a6cc  fsub fr3,fr2 */
        /* 8c07a6ce  fldi1 fr3 */
        /* 8c07a6d0  fadd fr3,fr2 */
        fr2 = (rdf32(r15) - rdf32(r13 + 0x50u)) + (1.0f);
        /* 8c07a6d2  bra 0x8c07a6ee; 8c07a6d4  mov #64,r0 */
        r0 = 0x40u;
    } else {
        /* 8c07a6d6  jsr @r12; 8c07a6d8  nop */
        a.r[0] = 0;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        r0 = tc_call(r12, &a);
        fr0 = u2f(r0);
        r13 = sh4_r(13);
        /* 8c07a6da  mov #64,r0 */
        r0 = 0x40u;
        /* 8c07a6dc  fmov.s fr0,@(r0,r13) */
        wrf32(r0 + r13, fr0);
        /* 8c07a6de  mov #80,r0 */
        /* 8c07a6e0  fmov.s @r15,fr2 */
        fr2 = rdf32(r15);
        /* 8c07a6e2  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0x50u);
        /* 8c07a6e4  mov #72,r0 */
        r0 = 0x48u;
        /* 8c07a6e6  fadd fr3,fr2 */
        /* 8c07a6e8  fldi1 fr3 */
        /* 8c07a6ea  fneg fr3 */
        /* 8c07a6ec  fadd fr3,fr2 */
        fr2 = (fr2 + fr3) + (-(1.0f));
    }
    /* 8c07a6ee  fmov.s fr2,@(r0,r13) */
    wrf32(r0 + r13, fr2);
    /* 8c07a6f0  add #8,r15 */
    r15 += 8u;
    /* 8c07a6f2  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c07a6f4  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c07a6f6  rts; 8c07a6f8  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
