#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

void fn_8c03a2f6(s32 param_r4, f32 param_fr8)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr8 = param_fr8;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c03a2f6  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c03a2f8  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c03a2fa  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c03a2fc  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c03a2fe  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c03a300  add #-4,r15 */
    r15 -= 4u;
    /* 8c03a302  mov.w @(0x8c03a398),r0 */
    /* 8c03a304  mov r4,r11 */
    r11 = r4;
    /* 8c03a306  mov.l @(r0,r11),r4 */
    r4 = rd32(r4 + 0x10cu);
    /* 8c03a308  mov.w @(0x8c03a39a),r0 */
    /* 8c03a30a  mov.l @(r0,r4),r13 */
    r13 = rd32(r4 + 0x20cu);
    /* 8c03a30c  tst r13,r13 */
    /* 8c03a30e  bf 0x8c03a314 */
    do {
        if (r13 != 0) {
            /* 8c03a314  mov #72,r0 */
            /* 8c03a316  mov.l @(0x8c03a3b0),r3 */
            /* 8c03a318  mov.l @(r0,r13),r2 */
            /* 8c03a31a  tst r3,r2 */
            /* 8c03a31c  bf 0x8c03a322 */
            if ((rd32(r13 + 0x48u) & 0x00040000u) != 0) {
                /* 8c03a322  mov.w @(0x8c03a39c),r0 */
                /* 8c03a324  mov.l @(r0,r4),r3 */
                /* 8c03a326  mov.w @(0x8c03a39e),r0 */
                /* 8c03a328  mov.l r3,@r15 */
                wr32(r15, rd32(r4 + 0x210u));
                /* 8c03a32a  mov.l @(r0,r11),r10 */
                r10 = rd32(r11 + 0x108u);
                /* 8c03a32c  mov #32,r0 */
                /* 8c03a32e  mov.l @(0x8c03a3b4),r3 */
                /* 8c03a330  mov r10,r12 */
                r12 = r10;
                /* 8c03a332  fmov.s @(r0,r12),fr6 */
                fr6 = rdf32(r10 + 0x20u);
                /* 8c03a334  mov #20,r0 */
                /* 8c03a336  mov.w @(0x8c03a3a0),r4 */
                r4 = 0xa8u;
                /* 8c03a338  fmov.s @(r0,r12),fr5 */
                fr5 = rdf32(r10 + 0x14u);
                /* 8c03a33a  mov #8,r0 */
                /* 8c03a33c  fmov.s @(r0,r12),fr4 */
                fr4 = rdf32(r10 + 0x8u);
                /* 8c03a33e  jsr @r3; 8c03a340  add r10,r4 */
                r4 += r10;
                sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                r0 = tc_call(0x8c061394u, &a);
                fr0 = u2f(r0);
                r11 = sh4_r(11); r13 = sh4_r(13);
                /* 8c03a342  mov.w @(0x8c03a3a2),r0 */
                /* 8c03a344  fmov fr0,fr3 */
                fr3 = fr0;
                /* 8c03a346  mov.l @(r0,r13),r5 */
                r5 = rd32(r13 + 0x94u);
                /* 8c03a348  mova @(0x8c03a3bc),r0 */
                /* 8c03a34a  fmov.s @r0,fr2 */
                /* 8c03a34c  fabs fr3 */
                /* 8c03a34e  fcmp/gt fr2,fr3 */
                t = f_abs(fr3) > rdf32(0x8c03a3bcu);
                /* 8c03a350  mov.l @r15,r4 */
                r4 = rd32(r15);
                /* 8c03a352  mov.l @(0x8c03a3b8),r6 */
                r6 = 0x8c0a76ccu;
                /* 8c03a354  mov.l @(24,r4),r4 */
                r4 = rd32(r4 + 24u);
                /* 8c03a356  fldi1 fr7 */
                fr7 = 1.0f;
                /* 8c03a358  fmov fr0,fr6 */
                fr6 = fr0;
                /* 8c03a35a  fneg fr7 */
                fr7 = -fr7;
                /* 8c03a35c  bf/s 0x8c03a3c0; 8c03a35e  fldi1 fr4 */
                fr4 = 1.0f;
                if (!t) {
                    /* 8c03a3c0  mov.w @(0x8c03a48e),r0 */
                    /* 8c03a3c2  mov.l @(r0,r11),r0 */
                    /* 8c03a3c4  mov.l @r0,r0 */
                    r0 = rd32(rd32(r11 + 0x100u));
                    /* 8c03a3c6  cmp/eq #10,r0 */
                    /* 8c03a3c8  bf 0x8c03a3ee */
                    if (r0 == 0xau) {
                        /* 8c03a3ca  mov.w @(0x8c03a490),r0 */
                        /* 8c03a3cc  mov.l @(r0,r11),r5 */
                        r5 = rd32(r11 + 0x108u);
                        /* 8c03a3ce  add #56,r0 */
                        /* 8c03a3d0  fmov.s @(r0,r5),fr3 */
                        /* 8c03a3d2  mova @(0x8c03a49c),r0 */
                        /* 8c03a3d4  fmov.s @r0,fr1 */
                        /* 8c03a3d6  fabs fr3 */
                        /* 8c03a3d8  fcmp/gt fr3,fr1 */
                        /* 8c03a3da  bt 0x8c03a420 */
                        if (rdf32(0x8c03a49cu) > f_abs(rdf32(r5 + 0x140u))) break;
                        /* 8c03a3dc  mov.w @(0x8c03a492),r0 */
                        /* 8c03a3de  fmov.s @r6,fr2 */
                        /* 8c03a3e0  fmov.s @(r0,r5),fr3 */
                        /* 8c03a3e2  add #-28,r0 */
                        /* 8c03a3e4  fmul fr3,fr2 */
                        /* 8c03a3e6  fmov.s @(r0,r5),fr3 */
                        /* 8c03a3e8  fabs fr3 */
                        /* 8c03a3ea  fmov fr2,fr8 */
                        /* 8c03a3ec  fdiv fr3,fr8 */
                        fr8 = (rdf32(r6) * rdf32(r5 + 0x140u)) / f_abs(rdf32(r5 + 0x124u));
                    }
                    /* 8c03a3ee  mova @(0x8c03a4a0),r0 */
                    /* 8c03a3f0  fmov.s @r4,fr6 */
                    fr6 = rdf32(r4);
                    /* 8c03a3f2  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c03a4a0u);
                    /* 8c03a3f4  mov #4,r0 */
                    /* 8c03a3f6  fmov.s @(r0,r4),fr5 */
                    fr5 = rdf32(r4 + 0x4u);
                    /* 8c03a3f8  fmul fr3,fr8 */
                    fr8 = fr8 * fr3;
                    /* 8c03a3fa  fadd fr8,fr6 */
                    fr6 = fr6 + fr8;
                    /* 8c03a3fc  fcmp/gt fr6,fr4 */
                    t = fr4 > fr6;
                    /* 8c03a3fe  bt/s 0x8c03a406; 8c03a400  fsub fr8,fr5 */
                    fr5 = fr5 - fr8;
                    if (t) {
                        /* 8c03a406  fcmp/gt fr7,fr6 */
                        /* 8c03a408  bt 0x8c03a40c */
                        if (!(fr6 > fr7)) {
                            /* 8c03a40a  fadd fr4,fr6 */
                            fr6 = fr6 + fr4;
                        }
                    } else {
                        /* 8c03a402  bra 0x8c03a40c; 8c03a404  fsub fr4,fr6 */
                        fr6 = fr6 - fr4;
                    }
                    /* 8c03a40c  fcmp/gt fr5,fr4 */
                    t = fr4 > fr5;
                    /* 8c03a40e  bt/s 0x8c03a416; 8c03a410  fmov.s fr6,@r4 */
                    wrf32(r4, fr6);
                    if (t) {
                        /* 8c03a416  fcmp/gt fr7,fr5 */
                        /* 8c03a418  bt 0x8c03a41c */
                        if (!(fr5 > fr7)) {
                            /* 8c03a41a  fadd fr4,fr5 */
                            fr5 = fr5 + fr4;
                        }
                    } else {
                        /* 8c03a412  bra 0x8c03a41c; 8c03a414  fsub fr4,fr5 */
                        fr5 = fr5 - fr4;
                    }
                } else {
                    /* 8c03a360  fmov.s @r6,fr0 */
                    /* 8c03a362  fmov fr6,fr3 */
                    /* 8c03a364  fmul fr0,fr3 */
                    /* 8c03a366  fmov.s @r5,fr0 */
                    /* 8c03a368  fmov.s @r4,fr5 */
                    /* 8c03a36a  fmac fr0,fr3,fr5 */
                    fr5 = sh4_fmac(rdf32(r5), (fr6 * rdf32(r6)), rdf32(r4));
                    /* 8c03a36c  fcmp/gt fr5,fr4 */
                    /* 8c03a36e  bt 0x8c03a374 */
                    if (fr4 > fr5) {
                        /* 8c03a374  fcmp/gt fr7,fr5 */
                        /* 8c03a376  bt 0x8c03a37a */
                        if (!(fr5 > fr7)) {
                            /* 8c03a378  fadd fr4,fr5 */
                            fr5 = fr5 + fr4;
                        }
                    } else {
                        /* 8c03a370  bra 0x8c03a37a; 8c03a372  fsub fr4,fr5 */
                        fr5 = fr5 - fr4;
                    }
                    /* 8c03a37a  mov #4,r0 */
                    /* 8c03a37c  fmov.s fr5,@r4 */
                    wrf32(r4, fr5);
                    /* 8c03a37e  fmov.s @r6,fr0 */
                    /* 8c03a380  fmov.s @(r0,r4),fr5 */
                    /* 8c03a382  fmul fr0,fr6 */
                    /* 8c03a384  fmov.s @(r0,r5),fr0 */
                    /* 8c03a386  fmac fr0,fr6,fr5 */
                    fr5 = sh4_fmac(rdf32(r5 + 0x4u), (fr6 * rdf32(r6)), rdf32(r4 + 0x4u));
                    /* 8c03a388  fcmp/gt fr5,fr4 */
                    /* 8c03a38a  bt 0x8c03a390 */
                    if (fr4 > fr5) {
                        /* 8c03a390  fcmp/gt fr7,fr5 */
                        /* 8c03a392  bt 0x8c03a41c */
                        if (!(fr5 > fr7)) {
                            /* 8c03a394  bra 0x8c03a41c; 8c03a396  fadd fr4,fr5 */
                            fr5 = fr5 + fr4;
                        }
                    } else {
                        /* 8c03a38c  bra 0x8c03a41c; 8c03a38e  fsub fr4,fr5 */
                        fr5 = fr5 - fr4;
                    }
                }
                /* 8c03a41c  mov #4,r0 */
                r0 = 0x4u;
                /* 8c03a41e  fmov.s fr5,@(r0,r4) */
                wrf32(r0 + r4, fr5);
            } else {
                /* 8c03a31e  bra 0x8c03a420; 8c03a320  nop */
            }
        } else {
            /* 8c03a310  bra 0x8c03a420; 8c03a312  nop */
        }
    } while (0);
    /* 8c03a420  add #4,r15 */
    r15 += 4u;
    /* 8c03a422  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c03a424  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c03a426  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c03a428  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c03a42a  rts; 8c03a42c  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
