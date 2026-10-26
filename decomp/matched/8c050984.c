#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

u32 fn_8c050984(s32 param_r4, u32 param_r5, s32 param_r6)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c050984  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c050986  tst r4,r4 */
    t = r4 == 0;
    /* 8c050988  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c05098a  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c05098c  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c05098e  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c050990  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c050992  bf/s 0x8c05099a; 8c050994  mov r5,r9 */
    r9 = r5;
    if (!t) {
        /* 8c05099a  mov.l @(56,r4),r13 */
        r13 = rd32(r4 + 56u);
        /* 8c05099c  tst r13,r13 */
        /* 8c05099e  bt 0x8c050a8c */
        if (r13 == 0) {
            /* 8c050a8c  mov #0,r0 */
            r0 = 0x0u;
        } else {
            /* 8c0509a0  mov #92,r0 */
            r0 = 0x5cu;
            /* 8c0509a2  mov.l @(r0,r13),r3 */
            /* 8c0509a4  tst r3,r3 */
            /* 8c0509a6  bt 0x8c050a8c */
            if (rd32(r13 + 0x5cu) == 0) {
                /* 8c050a8c  mov #0,r0 */
                r0 = 0x0u;
            } else {
                /* 8c0509a8  mov.l @(r0,r13),r5 */
                r5 = rd32(r0 + r13);
                /* 8c0509aa  mov #0,r7 */
                r7 = 0x0u;
                /* 8c0509ac  mov.w @(0x8c050a9c),r0 */
                r0 = 0x930u;
                /* 8c0509ae  mov r7,r11 */
                r11 = 0x0u;
                /* 8c0509b0  add #8,r5 */
                r5 += 8u;
                /* 8c0509b2  mov.l @(r0,r13),r2 */
                r2 = rd32(r13 + 0x930u);
                /* 8c0509b4  mov.l @r5,r3 */
                r3 = rd32(r5);
                /* 8c0509b6  tst r2,r2 */
                t = r2 == 0;
                /* 8c0509b8  bt/s 0x8c0509c4; 8c0509ba  add r3,r5 */
                r5 += r3;
                if (!t) {
                    /* 8c0509bc  mov.l @(r0,r13),r6 */
                    /* 8c0509be  add #8,r6 */
                    r6 = rd32(r0 + r13) + 8u;
                    /* 8c0509c0  mov.l @r6,r3 */
                    r3 = rd32(r6);
                    /* 8c0509c2  add r3,r6 */
                    r6 += r3;
                }
                /* 8c0509c4  mova @(0x8c050aa0),r0 */
                /* 8c0509c6  fldi1 fr7 */
                fr7 = 1.0f;
                /* 8c0509c8  fmov.s @r0,fr6 */
                fr6 = rdf32(0x8c050aa0u);
                /* 8c0509ca  mov #92,r0 */
                /* 8c0509cc  mov.l @(r0,r13),r3 */
                r3 = rd32(r13 + 0x5cu);
                /* 8c0509ce  mov #0,r1 */
                /* 8c0509d0  mov r7,r12 */
                r12 = r7;
                /* 8c0509d2  mov.l @(4,r3),r2 */
                /* 8c0509d4  cmp/hs r2,r1 */
                t = 0x0u >= rd32(r3 + 4u);
                /* 8c0509d6  bt/s 0x8c050a8c; 8c0509d8  mov #4,r8 */
                r8 = 0x4u;
                if (t) {
                    /* 8c050a8c  mov #0,r0 */
                    r0 = 0x0u;
                } else {
                    for (;;) {
                        /* 8c0509da  mov #92,r0 */
                        /* 8c0509dc  mov.l @(r0,r13),r0 */
                        /* 8c0509de  mov.l @(4,r0),r3 */
                        /* 8c0509e0  add #-1,r3 */
                        r3 = rd32(rd32(r13 + 0x5cu) + 4u) - 1u;
                        /* 8c0509e2  cmp/eq r3,r12 */
                        /* 8c0509e4  bf 0x8c0509ec */
                        if (r12 == r3) {
                            /* 8c0509e6  mov #92,r0 */
                            /* 8c0509e8  mov.l @(r0,r13),r5 */
                            /* 8c0509ea  add #8,r5 */
                            r5 = rd32(r13 + 0x5cu) + 8u;
                        }
                        /* 8c0509ec  mov.w @(0x8c050a9c),r0 */
                        /* 8c0509ee  mov.b @r5,r3 */
                        r3 = (u32)(s32)(s8)rd8(r5);
                        /* 8c0509f0  mov.l @(r0,r13),r2 */
                        r2 = rd32(r13 + 0x930u);
                        /* 8c0509f2  mov.l @(4,r5),r7 */
                        r7 = rd32(r5 + 4u);
                        /* 8c0509f4  extu.b r3,r3 */
                        r3 = r3 & 0xffu;
                        /* 8c0509f6  tst r2,r2 */
                        t = r2 == 0;
                        /* 8c0509f8  bt/s 0x8c050a64; 8c0509fa  add r3,r5 */
                        r5 += r3;
                        if (!t) {
                            /* 8c0509fc  mov #92,r0 */
                            /* 8c0509fe  mov.l @(r0,r13),r3 */
                            /* 8c050a00  mov.l @(4,r3),r2 */
                            /* 8c050a02  add #-1,r2 */
                            r2 = rd32(rd32(r13 + 0x5cu) + 4u) - 1u;
                            /* 8c050a04  cmp/eq r2,r12 */
                            /* 8c050a06  bf 0x8c050a0e */
                            if (r12 == r2) {
                                /* 8c050a08  mov.w @(0x8c050a9c),r0 */
                                /* 8c050a0a  mov.l @(r0,r13),r6 */
                                /* 8c050a0c  add #8,r6 */
                                r6 = rd32(r13 + 0x930u) + 8u;
                            }
                            /* 8c050a0e  lds r7,fpul */
                            fpul = r7;
                            /* 8c050a10  cmp/pz r7 */
                            t = (s32)r7 >= 0;
                            /* 8c050a12  mov.b @(1,r6),r0 */
                            /* 8c050a14  extu.b r0,r1 */
                            r1 = (u32)(s32)(s8)rd8(r6 + 1u) & 0xffu;
                            /* 8c050a16  bt/s 0x8c050a22; 8c050a18  float fpul,fr3 */
                            fr3 = (f32)(s32)fpul;
                            if (!t) {
                                /* 8c050a1a  mov.l @(0x8c050aa4),r3 */
                                /* 8c050a1c  lds r3,fpul */
                                /* 8c050a1e  fsts fpul,fr2 */
                                /* 8c050a20  fadd fr2,fr3 */
                                fr3 = fr3 + u2f(0x4f800000u);
                            }
                            /* 8c050a22  mov.w @(0x8c050a9e),r0 */
                            /* 8c050a24  cmp/pz r1 */
                            t = (s32)r1 >= 0;
                            /* 8c050a26  lds r1,fpul */
                            fpul = r1;
                            /* 8c050a28  fmov.s @(r0,r13),fr5 */
                            fr5 = rdf32(r13 + 0x934u);
                            /* 8c050a2a  bt/s 0x8c050a36; 8c050a2c  float fpul,fr2 */
                            fr2 = (f32)(s32)fpul;
                            if (!t) {
                                /* 8c050a2e  mov.l @(0x8c050aa4),r3 */
                                /* 8c050a30  lds r3,fpul */
                                /* 8c050a32  fsts fpul,fr1 */
                                /* 8c050a34  fadd fr1,fr2 */
                                fr2 = fr2 + u2f(0x4f800000u);
                            }
                            /* 8c050a36  fmov fr5,fr0 */
                            /* 8c050a38  fneg fr0 */
                            /* 8c050a3a  fadd fr7,fr0 */
                            /* 8c050a3c  fmul fr0,fr2 */
                            /* 8c050a3e  fmov fr5,fr0 */
                            /* 8c050a40  fmac fr0,fr3,fr2 */
                            fr2 = sh4_fmac(fr5, fr3, (fr2 * ((-fr5) + fr7)));
                            /* 8c050a42  fcmp/gt fr6,fr2 */
                            t = fr2 > fr6;
                            /* 8c050a44  bf/s 0x8c050a52; 8c050a46  fmov fr2,fr4 */
                            fr4 = fr2;
                            if (!t) {
                                /* 8c050a52  fmov fr4,fr3 */
                                fr3 = fr4;
                            } else {
                                /* 8c050a48  mova @(0x8c050aa8),r0 */
                                /* 8c050a4a  fmov fr4,fr3 */
                                fr3 = fr4;
                                /* 8c050a4c  fmov.s @r0,fr2 */
                                fr2 = rdf32(0x8c050aa8u);
                                /* 8c050a4e  bra 0x8c050a54; 8c050a50  fadd fr2,fr3 */
                                fr3 = fr3 + fr2;
                            }
                            /* 8c050a54  ftrc fr3,fpul */
                            fpul = (u32)sh4_ftrc(fr3);
                            /* 8c050a56  mov.b @r6,r1 */
                            /* 8c050a58  mov.l @(0x8c050aac),r3 */
                            /* 8c050a5a  extu.b r1,r1 */
                            r1 = (u32)(s32)(s8)rd8(r6) & 0xffu;
                            /* 8c050a5c  sts fpul,r7 */
                            r7 = fpul;
                            /* 8c050a5e  jsr @r3; 8c050a60  mov r8,r0 */
                            r0 = r8;
                            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                            a.r[0] = 0;
                            a.r[1] = 0;
                            a.r[2] = 0;
                            a.rlo[0] = r8;
                            a.rlo[1] = r1;
                            r0 = tc_call(0x8c067c64u, &a);
                            r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            /* 8c050a62  add r0,r6 */
                            r6 += r0;
                        }
                        /* 8c050a64  mov r11,r2 */
                        /* 8c050a66  add r7,r2 */
                        /* 8c050a68  cmp/hi r9,r2 */
                        /* 8c050a6a  bf 0x8c050a7e */
                        if ((r11 + r7) > r9) {
                            /* 8c050a6c  mov r11,r6 */
                            /* 8c050a6e  bsr 0x8c050934; 8c050a70  mov r12,r5 */
                            r5 = r12;
                            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                            a.r[0] = r4;
                            a.r[1] = r12;
                            a.r[2] = r11;
                            a.rlo[0] = 0;
                            a.rlo[1] = 0;
                            r0 = tc_call(0x8c050934u, &a);
                            r9 = sh4_r(9); r13 = sh4_r(13);
                            /* 8c050a72  mov.l @(0x8c050ab0),r3 */
                            /* 8c050a74  mov r9,r5 */
                            /* 8c050a76  jsr @r3; 8c050a78  mov r13,r4 */
                            r4 = r13;
                            a.r[0] = r13;
                            a.r[1] = r9;
                            a.r[2] = 0;
                            a.rlo[0] = 0;
                            a.rlo[1] = 0;
                            r0 = tc_call(0x8c06f78cu, &a);
                            r13 = sh4_r(13);
                            /* 8c050a7a  bra 0x8c050a8e; 8c050a7c  mov #1,r0 */
                            r0 = 0x1u;
                            break;
                        }
                        /* 8c050a7e  mov #92,r0 */
                        /* 8c050a80  mov.l @(r0,r13),r2 */
                        r2 = rd32(r13 + 0x5cu);
                        /* 8c050a82  add #1,r12 */
                        r12 += 1u;
                        /* 8c050a84  mov.l @(4,r2),r3 */
                        /* 8c050a86  cmp/hs r3,r12 */
                        t = r12 >= rd32(r2 + 4u);
                        /* 8c050a88  bf/s 0x8c0509da; 8c050a8a  add r7,r11 */
                        r11 += r7;
                        if (t) {
                            /* 8c050a8c  mov #0,r0 */
                            r0 = 0x0u;
                            break;
                        }
                    }
                }
            }
        }
    } else {
        /* 8c050996  bra 0x8c050a8c; 8c050998  nop */
        /* 8c050a8c  mov #0,r0 */
        r0 = 0x0u;
    }
    /* 8c050a8e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c050a90  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c050a92  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c050a94  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c050a96  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c050a98  rts; 8c050a9a  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
