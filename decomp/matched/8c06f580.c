#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c06f580(u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r6 = (u32)param_4;
    r7 = (u32)param_5;
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c06f580  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c06f582  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c06f584  mov.w @(0x8c06f674),r0 */
    /* 8c06f586  add r0,r15 */
    r15 += 0xfffffa1cu;
    /* 8c06f588  mov r4,r13 */
    r13 = r4;
    /* 8c06f58a  mov.l @r6,r2 */
    r2 = rd32(r6);
    /* 8c06f58c  mov.l @r5,r4 */
    r4 = rd32(r5);
    /* 8c06f58e  cmp/hs r2,r4 */
    t = r4 >= r2;
    /* 8c06f590  bt/s 0x8c06f598; 8c06f592  mov.l r2,@r15 */
    wr32(r15, r2);
    if (!t) {
        /* 8c06f594  bra 0x8c06f59a; 8c06f596  mov r4,r3 */
        r3 = r4;
    } else {
        /* 8c06f598  mov.l @r15,r3 */
        r3 = rd32(r15);
    }
    /* 8c06f59a  mov #64,r0 */
    /* 8c06f59c  mov.l r3,@(56,r13) */
    wr32(r13 + 56u, r3);
    /* 8c06f59e  mov.l r3,@(60,r13) */
    wr32(r13 + 60u, r3);
    /* 8c06f5a0  mov.l @(r0,r13),r4 */
    r4 = rd32(r13 + 0x40u);
    /* 8c06f5a2  mov #68,r0 */
    /* 8c06f5a4  mov.l @(r0,r13),r3 */
    r3 = rd32(r13 + 0x44u);
    /* 8c06f5a6  mov #64,r0 */
    /* 8c06f5a8  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c06f5aa  mov.l r3,@(r0,r13) */
    wr32(r13 + 0x40u, r3);
    /* 8c06f5ac  mov #68,r0 */
    /* 8c06f5ae  mov.l r4,@(r0,r13) */
    wr32(r13 + 0x44u, r4);
    /* 8c06f5b0  mov #76,r0 */
    /* 8c06f5b2  mov.l r7,@(r0,r13) */
    wr32(r13 + 0x4cu, r7);
    /* 8c06f5b4  mov #52,r0 */
    r0 = 0x34u;
    /* 8c06f5b6  fmov.s fr3,@(r0,r13) */
    wrf32(r0 + r13, fr3);
    /* 8c06f5b8  mov #92,r0 */
    /* 8c06f5ba  mov.l r5,@(r0,r13) */
    wr32(r13 + 0x5cu, r5);
    /* 8c06f5bc  mov #0,r3 */
    /* 8c06f5be  mov.w @(0x8c06f676),r0 */
    /* 8c06f5c0  mov r3,r5 */
    /* 8c06f5c2  mov.l r6,@(r0,r13) */
    wr32(r13 + 0x930u, r6);
    /* 8c06f5c4  mov #80,r0 */
    /* 8c06f5c6  mov.w @(0x8c06f678),r6 */
    /* 8c06f5c8  mov.l r3,@(r0,r13) */
    wr32(r13 + 0x50u, 0x0u);
    /* 8c06f5ca  mov #92,r0 */
    r0 = 0x5cu;
    /* 8c06f5cc  mov.l r3,@r13 */
    wr32(r13, 0x0u);
    /* 8c06f5ce  add r15,r6 */
    r6 = 0x2f4u + r15;
    /* 8c06f5d0  mov.l @(0x8c06f684),r3 */
    /* 8c06f5d2  jsr @r3; 8c06f5d4  mov.l @(r0,r13),r4 */
    r4 = rd32(r0 + r13);
    sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = 0x0u;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    r0 = tc_call(0x8c0500eau, &a);
    r13 = sh4_r(13);
    /* 8c06f5d6  mov #84,r1 */
    /* 8c06f5d8  mov.l @(0x8c06f684),r3 */
    /* 8c06f5da  add r13,r1 */
    /* 8c06f5dc  mov r15,r6 */
    /* 8c06f5de  mov.l r0,@r1 */
    wr32((r13 + 0x54u), r0);
    /* 8c06f5e0  add #4,r6 */
    r6 = r15 + 4u;
    /* 8c06f5e2  mov.w @(0x8c06f676),r0 */
    r0 = 0x930u;
    /* 8c06f5e4  mov #0,r5 */
    /* 8c06f5e6  jsr @r3; 8c06f5e8  mov.l @(r0,r13),r4 */
    r4 = rd32(r0 + r13);
    a.r[0] = r4;
    a.r[1] = 0x0u;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    r0 = tc_call(0x8c0500eau, &a);
    r13 = sh4_r(13);
    /* 8c06f5ea  mov.w @(0x8c06f67a),r0 */
    /* 8c06f5ec  fmov.s @(r0,r13),fr5 */
    fr5 = rdf32(r13 + 0x934u);
    /* 8c06f5ee  mov.w @(0x8c06f678),r0 */
    /* 8c06f5f0  mov.l @(r0,r15),r3 */
    r3 = rd32(r15 + 0x2f4u);
    /* 8c06f5f2  lds r3,fpul */
    fpul = r3;
    /* 8c06f5f4  cmp/pz r3 */
    t = (s32)r3 >= 0;
    /* 8c06f5f6  bt/s 0x8c06f602; 8c06f5f8  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    if (!t) {
        /* 8c06f5fa  mov.l @(0x8c06f688),r2 */
        /* 8c06f5fc  lds r2,fpul */
        /* 8c06f5fe  fsts fpul,fr2 */
        /* 8c06f600  fadd fr2,fr3 */
        fr3 = fr3 + u2f(0x4f800000u);
    }
    /* 8c06f602  fmov fr5,fr2 */
    fr2 = fr5;
    /* 8c06f604  mov.l @(4,r15),r3 */
    r3 = rd32(r15 + 4u);
    /* 8c06f606  fldi1 fr0 */
    /* 8c06f608  fneg fr2 */
    /* 8c06f60a  fadd fr0,fr2 */
    fr2 = (-fr2) + (1.0f);
    /* 8c06f60c  lds r3,fpul */
    fpul = r3;
    /* 8c06f60e  cmp/pz r3 */
    t = (s32)r3 >= 0;
    /* 8c06f610  bt/s 0x8c06f61c; 8c06f612  float fpul,fr1 */
    fr1 = (f32)(s32)fpul;
    if (!t) {
        /* 8c06f614  mov.l @(0x8c06f688),r2 */
        /* 8c06f616  lds r2,fpul */
        /* 8c06f618  fsts fpul,fr0 */
        /* 8c06f61a  fadd fr0,fr1 */
        fr1 = fr1 + u2f(0x4f800000u);
    }
    /* 8c06f61c  fmul fr1,fr2 */
    fr2 = fr2 * fr1;
    /* 8c06f61e  fmov fr3,fr0 */
    fr0 = fr3;
    /* 8c06f620  mova @(0x8c06f68c),r0 */
    /* 8c06f622  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c06f68cu);
    /* 8c06f624  fmac fr0,fr5,fr2 */
    fr2 = sh4_fmac(fr0, fr5, fr2);
    /* 8c06f626  fcmp/gt fr3,fr2 */
    t = fr2 > fr3;
    /* 8c06f628  bf/s 0x8c06f636; 8c06f62a  fmov fr2,fr4 */
    fr4 = fr2;
    if (t) {
        /* 8c06f62c  mova @(0x8c06f690),r0 */
        /* 8c06f62e  fmov fr4,fr3 */
        fr3 = fr4;
        /* 8c06f630  fmov.s @r0,fr2 */
        fr2 = rdf32(0x8c06f690u);
        /* 8c06f632  bra 0x8c06f638; 8c06f634  fadd fr2,fr3 */
        fr3 = fr3 + fr2;
    } else {
        /* 8c06f636  fmov fr4,fr3 */
        fr3 = fr4;
    }
    /* 8c06f638  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc(fr3);
    /* 8c06f63a  mov #88,r0 */
    /* 8c06f63c  mov.w @(0x8c06f67c),r6 */
    /* 8c06f63e  mov r15,r7 */
    /* 8c06f640  mov.l @(0x8c06f694),r3 */
    /* 8c06f642  add #12,r7 */
    r7 = r15 + 12u;
    /* 8c06f644  add r15,r6 */
    r6 = 0x2fcu + r15;
    /* 8c06f646  sts fpul,r2 */
    /* 8c06f648  mov.l r2,@(r0,r13) */
    wr32(r13 + 0x58u, fpul);
    /* 8c06f64a  mov.w @(0x8c06f67a),r0 */
    /* 8c06f64c  fmov.s @(r0,r13),fr4 */
    fr4 = rdf32(r13 + 0x934u);
    /* 8c06f64e  mov #72,r0 */
    /* 8c06f650  mov.l @(r0,r13),r5 */
    r5 = rd32(r13 + 0x48u);
    /* 8c06f652  mov #92,r0 */
    /* 8c06f654  mov.l @(r0,r13),r4 */
    r4 = rd32(r13 + 0x5cu);
    /* 8c06f656  add #8,r5 */
    r5 += 8u;
    /* 8c06f658  jsr @r3; 8c06f65a  mov.l @r4,r4 */
    r4 = rd32(r4);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c0510ceu, &a);
    r13 = sh4_r(13);
    /* 8c06f65c  mov.w @(0x8c06f67e),r0 */
    /* 8c06f65e  mov.l @(8,r15),r3 */
    r3 = rd32(r15 + 8u);
    /* 8c06f660  mov.l @(r0,r15),r2 */
    r2 = rd32(r15 + 0x2f8u);
    /* 8c06f662  mov.l @r13,r1 */
    r1 = rd32(r13);
    /* 8c06f664  or r3,r2 */
    r2 |= r3;
    /* 8c06f666  or r2,r1 */
    r1 |= r2;
    /* 8c06f668  mov.l r1,@r13 */
    wr32(r13, r1);
    /* 8c06f66a  mov.w @(0x8c06f680),r1 */
    /* 8c06f66c  add r1,r15 */
    r15 += 0x5e4u;
    /* 8c06f66e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c06f670  rts; 8c06f672  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13);
    return;
}
