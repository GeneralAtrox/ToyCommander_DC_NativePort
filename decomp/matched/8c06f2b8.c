#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c06f2b8(u32 param_2, u32 param_3, u32 param_4)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r6 = (u32)param_4;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c06f2b8  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c06f2ba  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c06f2bc  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c06f2be  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c06f2c0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c06f2c2  mov.w @(0x8c06f3d6),r0 */
    /* 8c06f2c4  add r0,r15 */
    r15 += 0xfffffa04u;
    /* 8c06f2c6  mov.w @(0x8c06f3d8),r0 */
    /* 8c06f2c8  mov r4,r13 */
    r13 = r4;
    /* 8c06f2ca  mov.l @(0x8c06f3e0),r12 */
    r12 = 0x8c0500eau;
    /* 8c06f2cc  mov.l r6,@(8,r15) */
    wr32(r15 + 8u, r6);
    /* 8c06f2ce  mov.l @(r0,r13),r3 */
    /* 8c06f2d0  tst r3,r3 */
    t = rd32(r4 + 0x930u) == 0;
    /* 8c06f2d2  bf/s 0x8c06f318; 8c06f2d4  mov r5,r10 */
    r10 = r5;
    if (t) {
        /* 8c06f2d6  mov #64,r0 */
        /* 8c06f2d8  mov r10,r5 */
        /* 8c06f2da  mov.l @(r0,r13),r6 */
        r6 = rd32(r13 + 0x40u);
        /* 8c06f2dc  mov #92,r0 */
        r0 = 0x5cu;
        /* 8c06f2de  jsr @r12; 8c06f2e0  mov.l @(r0,r13),r4 */
        r4 = rd32(r0 + r13);
        sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r10;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        r0 = tc_call(r12, &a);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c06f2e2  mov #84,r1 */
        /* 8c06f2e4  add r13,r1 */
        /* 8c06f2e6  mov.l r0,@r1 */
        wr32((r13 + 0x54u), r0);
        /* 8c06f2e8  mov #84,r0 */
        /* 8c06f2ea  mov.l @(r0,r13),r3 */
        /* 8c06f2ec  mov #80,r0 */
        /* 8c06f2ee  mov.l r3,@(r0,r13) */
        wr32(r13 + 0x50u, rd32(r13 + 0x54u));
        /* 8c06f2f0  mov #72,r0 */
        /* 8c06f2f2  mov.l @(r0,r13),r6 */
        r6 = rd32(r13 + 0x48u);
        /* 8c06f2f4  mov #84,r0 */
        /* 8c06f2f6  mov.l @(r0,r13),r5 */
        r5 = rd32(r13 + 0x54u);
        /* 8c06f2f8  mov #92,r0 */
        r0 = 0x5cu;
        /* 8c06f2fa  jsr @r12; 8c06f2fc  mov.l @(r0,r13),r4 */
        r4 = rd32(r0 + r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        r0 = tc_call(r12, &a);
        r13 = sh4_r(13);
        /* 8c06f2fe  mov #84,r1 */
        /* 8c06f300  add r13,r1 */
        /* 8c06f302  mov.l r0,@r1 */
        wr32((r13 + 0x54u), r0);
        /* 8c06f304  mov #72,r0 */
        /* 8c06f306  mov.l @(r0,r13),r3 */
        /* 8c06f308  mov #88,r0 */
        /* 8c06f30a  mov.l @r3,r2 */
        /* 8c06f30c  mov.l r2,@(r0,r13) */
        wr32(r13 + 0x58u, rd32(rd32(r13 + 0x48u)));
        /* 8c06f30e  mov #76,r0 */
        /* 8c06f310  mov.l @(8,r15),r3 */
        /* 8c06f312  mov.l r3,@(r0,r13) */
        wr32(r13 + 0x4cu, rd32(r15 + 8u));
        /* 8c06f314  bra 0x8c06f440; 8c06f316  nop */
    } else {
        /* 8c06f318  mov.w @(0x8c06f3da),r6 */
        /* 8c06f31a  mov #92,r0 */
        r0 = 0x5cu;
        /* 8c06f31c  mov r10,r5 */
        /* 8c06f31e  add r15,r6 */
        r6 = 0x30cu + r15;
        /* 8c06f320  jsr @r12; 8c06f322  mov.l @(r0,r13),r4 */
        r4 = rd32(r0 + r13);
        sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r10;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        r0 = tc_call(r12, &a);
        r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c06f324  mov r0,r11 */
        r11 = r0;
        /* 8c06f326  mov.w @(0x8c06f3d8),r0 */
        r0 = 0x930u;
        /* 8c06f328  mov r15,r6 */
        /* 8c06f32a  mov r10,r5 */
        /* 8c06f32c  add #28,r6 */
        r6 = r15 + 28u;
        /* 8c06f32e  jsr @r12; 8c06f330  mov.l @(r0,r13),r4 */
        r4 = rd32(r0 + r13);
        sh4_set_r(11, r11);
        a.r[0] = r4;
        a.r[1] = r10;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        r0 = tc_call(r12, &a);
        r11 = sh4_r(11); r13 = sh4_r(13);
        /* 8c06f332  mov #80,r0 */
        /* 8c06f334  mov.w @(0x8c06f3de),r6 */
        /* 8c06f336  mov.l r11,@(r0,r13) */
        wr32(r13 + 0x50u, r11);
        /* 8c06f338  mov r15,r7 */
        /* 8c06f33a  mov.w @(0x8c06f3dc),r0 */
        /* 8c06f33c  add r15,r6 */
        r6 = 0x314u + r15;
        /* 8c06f33e  add #36,r7 */
        r7 = r15 + 36u;
        /* 8c06f340  fmov.s @(r0,r13),fr4 */
        fr4 = rdf32(r13 + 0x934u);
        /* 8c06f342  mov #64,r0 */
        /* 8c06f344  mov.l @(r0,r13),r5 */
        r5 = rd32(r13 + 0x40u);
        /* 8c06f346  mov #92,r0 */
        /* 8c06f348  mov.l @(r0,r13),r4 */
        r4 = rd32(r13 + 0x5cu);
        /* 8c06f34a  mov.w @(0x8c06f3d8),r0 */
        /* 8c06f34c  add #8,r5 */
        r5 += 8u;
        /* 8c06f34e  mov.l r4,@(24,r15) */
        wr32(r15 + 24u, r4);
        /* 8c06f350  mov.l @r4,r4 */
        r4 = rd32(r4);
        /* 8c06f352  mov.l r4,@(4,r15) */
        wr32(r15 + 4u, r4);
        /* 8c06f354  mov.l @(r0,r13),r3 */
        r3 = rd32(r13 + 0x930u);
        /* 8c06f356  mov.l r3,@(20,r15) */
        wr32(r15 + 20u, r3);
        /* 8c06f358  mov.l @r3,r2 */
        r2 = rd32(r3);
        /* 8c06f35a  cmp/hs r2,r4 */
        t = r4 >= r2;
        /* 8c06f35c  bt/s 0x8c06f364; 8c06f35e  mov.l r2,@r15 */
        wr32(r15, r2);
        if (!t) {
            /* 8c06f360  bra 0x8c06f366; 8c06f362  mov.l @(4,r15),r4 */
            r4 = rd32(r15 + 4u);
        } else {
            /* 8c06f364  mov.l @r15,r4 */
            r4 = rd32(r15);
        }
        /* 8c06f366  mov.l @(0x8c06f3e4),r2 */
        /* 8c06f368  jsr @r2; 8c06f36a  nop */
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        r0 = tc_call(0x8c0510ceu, &a);
        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c06f36c  mov.w @(0x8c06f3da),r6 */
        /* 8c06f36e  mov #92,r0 */
        r0 = 0x5cu;
        /* 8c06f370  mov r11,r5 */
        /* 8c06f372  add r15,r6 */
        r6 = 0x30cu + r15;
        /* 8c06f374  jsr @r12; 8c06f376  mov.l @(r0,r13),r4 */
        r4 = rd32(r0 + r13);
        a.r[0] = r4;
        a.r[1] = r11;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        r0 = tc_call(r12, &a);
        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c06f378  mov #84,r1 */
        /* 8c06f37a  mov r15,r6 */
        /* 8c06f37c  add r13,r1 */
        /* 8c06f37e  mov r11,r5 */
        /* 8c06f380  mov.l r0,@r1 */
        wr32((r13 + 0x54u), r0);
        /* 8c06f382  add #28,r6 */
        r6 = r15 + 28u;
        /* 8c06f384  mov.w @(0x8c06f3d8),r0 */
        r0 = 0x930u;
        /* 8c06f386  jsr @r12; 8c06f388  mov.l @(r0,r13),r4 */
        r4 = rd32(r0 + r13);
        a.r[0] = r4;
        a.r[1] = r11;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        r0 = tc_call(r12, &a);
        r13 = sh4_r(13);
        /* 8c06f38a  mov.w @(0x8c06f3dc),r0 */
        /* 8c06f38c  fmov.s @(r0,r13),fr5 */
        fr5 = rdf32(r13 + 0x934u);
        /* 8c06f38e  mov.w @(0x8c06f3da),r0 */
        /* 8c06f390  mov.l @(r0,r15),r3 */
        r3 = rd32(r15 + 0x30cu);
        /* 8c06f392  lds r3,fpul */
        fpul = r3;
        /* 8c06f394  cmp/pz r3 */
        t = (s32)r3 >= 0;
        /* 8c06f396  bt/s 0x8c06f3a2; 8c06f398  float fpul,fr3 */
        fr3 = (f32)(s32)fpul;
        if (!t) {
            /* 8c06f39a  mov.l @(0x8c06f3e8),r2 */
            /* 8c06f39c  lds r2,fpul */
            /* 8c06f39e  fsts fpul,fr2 */
            /* 8c06f3a0  fadd fr2,fr3 */
            fr3 = fr3 + u2f(0x4f800000u);
        }
        /* 8c06f3a2  fmov fr5,fr2 */
        fr2 = fr5;
        /* 8c06f3a4  mov.l @(28,r15),r3 */
        r3 = rd32(r15 + 28u);
        /* 8c06f3a6  fldi1 fr0 */
        /* 8c06f3a8  fneg fr2 */
        /* 8c06f3aa  fadd fr0,fr2 */
        fr2 = (-fr2) + (1.0f);
        /* 8c06f3ac  lds r3,fpul */
        fpul = r3;
        /* 8c06f3ae  cmp/pz r3 */
        t = (s32)r3 >= 0;
        /* 8c06f3b0  bt/s 0x8c06f3bc; 8c06f3b2  float fpul,fr1 */
        fr1 = (f32)(s32)fpul;
        if (!t) {
            /* 8c06f3b4  mov.l @(0x8c06f3e8),r2 */
            /* 8c06f3b6  lds r2,fpul */
            /* 8c06f3b8  fsts fpul,fr0 */
            /* 8c06f3ba  fadd fr0,fr1 */
            fr1 = fr1 + u2f(0x4f800000u);
        }
        /* 8c06f3bc  fmul fr1,fr2 */
        fr2 = fr2 * fr1;
        /* 8c06f3be  fmov fr3,fr0 */
        fr0 = fr3;
        /* 8c06f3c0  mova @(0x8c06f3ec),r0 */
        /* 8c06f3c2  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c06f3ecu);
        /* 8c06f3c4  fmac fr0,fr5,fr2 */
        fr2 = sh4_fmac(fr0, fr5, fr2);
        /* 8c06f3c6  fcmp/gt fr3,fr2 */
        t = fr2 > fr3;
        /* 8c06f3c8  bf/s 0x8c06f3f4; 8c06f3ca  fmov fr2,fr4 */
        fr4 = fr2;
        if (t) {
            /* 8c06f3cc  mova @(0x8c06f3f0),r0 */
            /* 8c06f3ce  fmov fr4,fr3 */
            fr3 = fr4;
            /* 8c06f3d0  fmov.s @r0,fr2 */
            fr2 = rdf32(0x8c06f3f0u);
            /* 8c06f3d2  bra 0x8c06f3f6; 8c06f3d4  fadd fr2,fr3 */
            fr3 = fr3 + fr2;
        } else {
            /* 8c06f3f4  fmov fr4,fr3 */
            fr3 = fr4;
        }
        /* 8c06f3f6  ftrc fr3,fpul */
        fpul = (u32)sh4_ftrc(fr3);
        /* 8c06f3f8  mov #88,r0 */
        /* 8c06f3fa  mov.w @(0x8c06f508),r6 */
        /* 8c06f3fc  mov r15,r7 */
        /* 8c06f3fe  add #36,r7 */
        r7 = r15 + 36u;
        /* 8c06f400  add r15,r6 */
        r6 = 0x314u + r15;
        /* 8c06f402  sts fpul,r2 */
        /* 8c06f404  mov.l r2,@(r0,r13) */
        wr32(r13 + 0x58u, fpul);
        /* 8c06f406  mov.w @(0x8c06f506),r0 */
        /* 8c06f408  fmov.s @(r0,r13),fr4 */
        fr4 = rdf32(r13 + 0x934u);
        /* 8c06f40a  mov #72,r0 */
        /* 8c06f40c  mov.l @(r0,r13),r5 */
        r5 = rd32(r13 + 0x48u);
        /* 8c06f40e  mov #92,r0 */
        /* 8c06f410  mov.l @(r0,r13),r4 */
        r4 = rd32(r13 + 0x5cu);
        /* 8c06f412  mov.w @(0x8c06f50a),r0 */
        /* 8c06f414  add #8,r5 */
        r5 += 8u;
        /* 8c06f416  mov.l r4,@(16,r15) */
        wr32(r15 + 16u, r4);
        /* 8c06f418  mov.l @r4,r4 */
        r4 = rd32(r4);
        /* 8c06f41a  mov.l r4,@r15 */
        wr32(r15, r4);
        /* 8c06f41c  mov.l @(r0,r13),r3 */
        r3 = rd32(r13 + 0x930u);
        /* 8c06f41e  mov.l r3,@(12,r15) */
        wr32(r15 + 12u, r3);
        /* 8c06f420  mov.l @r3,r2 */
        r2 = rd32(r3);
        /* 8c06f422  cmp/hs r2,r4 */
        t = r4 >= r2;
        /* 8c06f424  bt/s 0x8c06f42c; 8c06f426  mov.l r2,@(4,r15) */
        wr32(r15 + 4u, r2);
        if (!t) {
            /* 8c06f428  bra 0x8c06f42e; 8c06f42a  mov.l @r15,r4 */
            r4 = rd32(r15);
        } else {
            /* 8c06f42c  mov.l @(4,r15),r4 */
            r4 = rd32(r15 + 4u);
        }
        /* 8c06f42e  mov.l @(0x8c06f510),r2 */
        /* 8c06f430  jsr @r2; 8c06f432  nop */
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        r0 = tc_call(0x8c0510ceu, &a);
        r13 = sh4_r(13);
        /* 8c06f434  mov.w @(0x8c06f50c),r0 */
        /* 8c06f436  mov.l @(r0,r15),r3 */
        /* 8c06f438  mov #76,r0 */
        /* 8c06f43a  mov.l r3,@r13 */
        wr32(r13, rd32(r15 + 0x310u));
        /* 8c06f43c  mov.l @(8,r15),r2 */
        /* 8c06f43e  mov.l r2,@(r0,r13) */
        wr32(r13 + 0x4cu, rd32(r15 + 8u));
    }
    /* 8c06f440  mov.w @(0x8c06f50e),r1 */
    /* 8c06f442  mov #52,r0 */
    r0 = 0x34u;
    /* 8c06f444  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c06f446  fmov.s fr3,@(r0,r13) */
    wrf32(r0 + r13, fr3);
    /* 8c06f448  add r1,r15 */
    r15 += 0x5fcu;
    /* 8c06f44a  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c06f44c  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c06f44e  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c06f450  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c06f452  rts; 8c06f454  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
