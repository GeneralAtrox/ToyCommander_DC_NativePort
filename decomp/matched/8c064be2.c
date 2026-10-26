#include "tc_rt.h"

void fn_8c064be2(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0, fl_ = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fl_; (void)fr0; (void)fr1; (void)fr2; (void)fr3;
    /* 8c064be2  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c064be4  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c064be6  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c064be8  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c064bea  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c064bec  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c064bee  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c064bf0  add #-16,r15 */
    r15 -= 16u;
    /* 8c064bf2  mov r4,r11 */
    r11 = r4;
    /* 8c064bf4  tst r11,r11 */
    t = r4 == 0;
    /* 8c064bf6  mov r5,r8 */
    r8 = r5;
    /* 8c064bf8  bf/s 0x8c064c00; 8c064bfa  mov r6,r9 */
    r9 = r6;
    do {
        if (!t) {
            /* 8c064c00  mov.l @(28,r11),r2 */
            /* 8c064c02  tst r2,r2 */
            /* 8c064c04  bf 0x8c064c0a */
            if (rd32(r11 + 28u) != 0) {
                /* 8c064c0a  mov.l @(28,r11),r3 */
                /* 8c064c0c  mov.l @(0x8c064c70),r2 */
                /* 8c064c0e  mov.l @r3,r1 */
                r1 = rd32(rd32(r11 + 28u));
                /* 8c064c10  tst r2,r1 */
                /* 8c064c12  bf 0x8c064c18 */
                if ((r1 & 0x20000000u) != 0) {
                    /* 8c064c18  mov.l @(4,r11),r4 */
                    r4 = rd32(r11 + 4u);
                    /* 8c064c1a  mov.l @(0x8c064c74),r0 */
                    r0 = 0x8c0fd674u;
                    /* 8c064c1c  tst r4,r4 */
                    t = r4 == 0;
                    /* 8c064c1e  bf/s 0x8c064c26; 8c064c20  mov.l @r0,r12 */
                    r12 = rd32(r0);
                    if (!t) {
                        /* 8c064c26  mov.l @(28,r11),r2 */
                        r2 = rd32(r11 + 28u);
                        /* 8c064c28  mov #104,r0 */
                        /* 8c064c2a  mov.l @(0x8c064c78),r7 */
                        r7 = 0x8c0a76c4u;
                        /* 8c064c2c  fmov.s @(r0,r2),fr3 */
                        fr3 = rdf32(r2 + 0x68u);
                        /* 8c064c2e  mov.l @(32,r4),r2 */
                        r2 = rd32(r4 + 32u);
                        /* 8c064c30  ftrc fr3,fpul */
                        fpul = (u32)sh4_ftrc(fr3);
                        /* 8c064c32  mov.l @r7,r1 */
                        r1 = rd32(0x8c0a76c4u);
                        /* 8c064c34  sts fpul,r3 */
                        /* 8c064c36  add r2,r3 */
                        r3 = fpul + r2;
                        /* 8c064c38  cmp/hs r3,r1 */
                        /* 8c064c3a  bt 0x8c064c7c */
                        /* 8c064c3c  mov.l @r11,r0 */
                        /* 8c064c3e  cmp/eq #1,r0 */
                        /* 8c064c40  bt 0x8c064c7c */
                        if (r1 >= r3 || rd32(r11) == 0x1u) {
                            /* 8c064c7c  mov.l @(0x8c064e34),r2 */
                            /* 8c064c7e  mov.l @(0x8c064e38),r10 */
                            r10 = 0x8c068220u;
                            /* 8c064c80  mov.l @r2,r5 */
                            r5 = rd32(0x8c0a84b8u);
                            /* 8c064c82  cmp/pl r5 */
                            t = (s32)r5 > 0;
                            /* 8c064c84  bt/s 0x8c064c8c; 8c064c86  mov #0,r6 */
                            r6 = 0x0u;
                            if (t) {
                                for (;;) {
                                    /* 8c064c8c  mov.l @r12,r2 */
                                    /* 8c064c8e  tst r2,r2 */
                                    /* 8c064c90  bt 0x8c064c96 */
                                    if (rd32(r12) == 0) {
                                        fl_ = 2u;
                                        break;
                                    }
                                    /* 8c064c92  bra 0x8c064e16; 8c064c94  nop */
                                    /* 8c064e16  add #-1,r5 */
                                    r5 -= 1u;
                                    /* 8c064e18  cmp/pl r5 */
                                    t = (s32)r5 > 0;
                                    /* 8c064e1a  bf/s 0x8c064e22; 8c064e1c  add #92,r12 */
                                    r12 += 92u;
                                    if (!t) {
                                        fl_ = 1u;
                                        break;
                                    }
                                    /* 8c064e1e  bra 0x8c064c8c; 8c064e20  nop */
                                }
                                if (fl_ == 2u) {
                                    fl_ = 0u;
                                } else if (fl_ == 1u) {
                                    fl_ = 0u;
                                    break;
                                }
                                /* 8c064c96  mov.l @(0x8c064e3c),r3 */
                                /* 8c064c98  mov r4,r2 */
                                /* 8c064c9a  mov r12,r1 */
                                /* 8c064c9c  jsr @r3; 8c064c9e  mov #92,r0 */
                                r0 = 0x5cu;
                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12);
                                a.rlo[0] = 0x5cu;
                                a.rlo[1] = r12;
                                a.rlo[2] = r4;
                                r0 = tc_call(0x8c081c2cu, &a);
                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
                                /* 8c064ca0  mov r4,r2 */
                                /* 8c064ca2  cmp/eq r2,r12 */
                                t = r12 == r4;
                                /* 8c064ca4  mov.l r12,@(4,r11) */
                                wr32(r11 + 4u, r12);
                                /* 8c064ca6  bf/s 0x8c064cac; 8c064ca8  mov.l r4,@(4,r12) */
                                wr32(r12 + 4u, r4);
                                if (t) {
                                    /* 8c064caa  mov.l r6,@(4,r12) */
                                    wr32(r12 + 4u, r6);
                                }
                                /* 8c064cac  mov.l @r7,r2 */
                                r2 = rd32(r7);
                                /* 8c064cae  fldi0 fr2 */
                                fr2 = 0.0f;
                                /* 8c064cb0  mov.l r2,@(32,r12) */
                                wr32(r12 + 32u, r2);
                                /* 8c064cb2  mov.l @(28,r11),r3 */
                                /* 8c064cb4  mov.l @(16,r3),r3 */
                                r3 = rd32(rd32(r11 + 28u) + 16u);
                                /* 8c064cb6  add r3,r2 */
                                r2 += r3;
                                /* 8c064cb8  mov.l r2,@(36,r12) */
                                wr32(r12 + 36u, r2);
                                /* 8c064cba  mov r12,r2 */
                                /* 8c064cbc  mov.l @(28,r11),r3 */
                                r3 = rd32(r11 + 28u);
                                /* 8c064cbe  add #64,r2 */
                                r2 = r12 + 64u;
                                /* 8c064cc0  add #64,r3 */
                                r3 += 64u;
                                /* 8c064cc2  mov.l @r3,r1 */
                                r1 = rd32(r3);
                                /* 8c064cc4  mov.l @(4,r3),r0 */
                                r0 = rd32(r3 + 4u);
                                /* 8c064cc6  mov.l r1,@r2 */
                                wr32(r2, r1);
                                /* 8c064cc8  mov.l r0,@(4,r2) */
                                wr32(r2 + 4u, r0);
                                /* 8c064cca  mov #76,r0 */
                                r0 = 0x4cu;
                                /* 8c064ccc  mov.l @(8,r3),r1 */
                                /* 8c064cce  mov.l r1,@(8,r2) */
                                wr32(r2 + 8u, rd32(r3 + 8u));
                                /* 8c064cd0  mov.l @(28,r11),r2 */
                                r2 = rd32(r11 + 28u);
                                /* 8c064cd2  fmov.s @(r0,r2),fr3 */
                                /* 8c064cd4  fcmp/eq fr2,fr3 */
                                /* 8c064cd6  bt 0x8c064d5a */
                                if (rdf32(r2 + 0x4cu) != fr2) {
                                    /* 8c064cd8  mov.l @(28,r11),r1 */
                                    r1 = rd32(r11 + 28u);
                                    /* 8c064cda  mov r12,r13 */
                                    /* 8c064cdc  fldi1 fr1 */
                                    fr1 = 1.0f;
                                    /* 8c064cde  add #64,r13 */
                                    r13 = r12 + 64u;
                                    /* 8c064ce0  fmov.s @(r0,r1),fr3 */
                                    fr3 = rdf32(r0 + r1);
                                    /* 8c064ce2  mov #4,r0 */
                                    r0 = 0x4u;
                                    /* 8c064ce4  fmov.s fr3,@(r0,r15) */
                                    wrf32(r0 + r15, fr3);
                                    /* 8c064ce6  mova @(0x8c064e40),r0 */
                                    /* 8c064ce8  fmov.s @r0,fr3 */
                                    fr3 = rdf32(0x8c064e40u);
                                    /* 8c064cea  mov #4,r0 */
                                    /* 8c064cec  fmov.s @(r0,r15),fr2 */
                                    fr2 = rdf32(r15 + 0x4u);
                                    /* 8c064cee  mov #12,r0 */
                                    r0 = 0xcu;
                                    /* 8c064cf0  fmul fr3,fr2 */
                                    /* 8c064cf2  fsub fr2,fr1 */
                                    fr1 = fr1 - (fr2 * fr3);
                                    /* 8c064cf4  jsr @r10; 8c064cf6  fmov.s fr1,@(r0,r15) */
                                    wrf32(r0 + r15, fr1);
                                    sh4_set_r(13, r13);
                                    a.rlo[0] = r0;
                                    a.rlo[1] = r1;
                                    a.rlo[2] = r2;
                                    r0 = tc_call(r10, &a);
                                    r10 = sh4_r(10); r13 = sh4_r(13);
                                    /* 8c064cf8  lds r0,fpul */
                                    fpul = r0;
                                    /* 8c064cfa  mov #4,r0 */
                                    /* 8c064cfc  fmov.s @(r0,r15),fr2 */
                                    fr2 = rdf32(r15 + 0x4u);
                                    /* 8c064cfe  mova @(0x8c064e44),r0 */
                                    /* 8c064d00  fmov.s @r0,fr0 */
                                    fr0 = rdf32(0x8c064e44u);
                                    /* 8c064d02  mov #12,r0 */
                                    /* 8c064d04  float fpul,fr3 */
                                    /* 8c064d06  fmul fr3,fr2 */
                                    fr2 = fr2 * ((f32)(s32)fpul);
                                    /* 8c064d08  fmov.s @(r0,r15),fr3 */
                                    fr3 = rdf32(r15 + 0xcu);
                                    /* 8c064d0a  mov #4,r0 */
                                    /* 8c064d0c  add r13,r0 */
                                    r0 = 0x4u + r13;
                                    /* 8c064d0e  fmac fr0,fr2,fr3 */
                                    fr3 = sh4_fmac(fr0, fr2, fr3);
                                    /* 8c064d10  fmov.s @r13,fr2 */
                                    /* 8c064d12  fmul fr3,fr2 */
                                    fr2 = rdf32(r13) * fr3;
                                    /* 8c064d14  fmov.s fr2,@r13 */
                                    wrf32(r13, fr2);
                                    /* 8c064d16  jsr @r10; 8c064d18  mov.l r0,@-r15 */
                                    r15 -= 4u;
                                    wr32(r15, r0);
                                    a.rlo[0] = r0;
                                    a.rlo[1] = r1;
                                    a.rlo[2] = r2;
                                    r0 = tc_call(r10, &a);
                                    r10 = sh4_r(10); r13 = sh4_r(13);
                                    /* 8c064d1a  lds r0,fpul */
                                    fpul = r0;
                                    /* 8c064d1c  mov #8,r0 */
                                    /* 8c064d1e  fmov.s @(r0,r15),fr2 */
                                    fr2 = rdf32(r15 + 0x8u);
                                    /* 8c064d20  mova @(0x8c064e44),r0 */
                                    /* 8c064d22  fmov.s @r0,fr0 */
                                    fr0 = rdf32(0x8c064e44u);
                                    /* 8c064d24  mov #16,r0 */
                                    /* 8c064d26  float fpul,fr3 */
                                    /* 8c064d28  fmul fr3,fr2 */
                                    fr2 = fr2 * ((f32)(s32)fpul);
                                    /* 8c064d2a  fmov.s @(r0,r15),fr3 */
                                    fr3 = rdf32(r15 + 0x10u);
                                    /* 8c064d2c  mov.l @r15+,r3 */
                                    r3 = rd32(r15);
                                    r15 += 4u;
                                    /* 8c064d2e  mov #8,r0 */
                                    /* 8c064d30  add r13,r0 */
                                    r0 = 0x8u + r13;
                                    /* 8c064d32  fmac fr0,fr2,fr3 */
                                    fr3 = sh4_fmac(fr0, fr2, fr3);
                                    /* 8c064d34  fmov.s @r3,fr2 */
                                    /* 8c064d36  fmul fr3,fr2 */
                                    fr2 = rdf32(r3) * fr3;
                                    /* 8c064d38  fmov.s fr2,@r3 */
                                    wrf32(r3, fr2);
                                    /* 8c064d3a  jsr @r10; 8c064d3c  mov.l r0,@-r15 */
                                    r15 -= 4u;
                                    wr32(r15, r0);
                                    a.rlo[0] = r0;
                                    a.rlo[1] = r1;
                                    a.rlo[2] = r2;
                                    r0 = tc_call(r10, &a);
                                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
                                    /* 8c064d3e  lds r0,fpul */
                                    fpul = r0;
                                    /* 8c064d40  mov #8,r0 */
                                    /* 8c064d42  fmov.s @(r0,r15),fr2 */
                                    fr2 = rdf32(r15 + 0x8u);
                                    /* 8c064d44  mova @(0x8c064e44),r0 */
                                    /* 8c064d46  fmov.s @r0,fr0 */
                                    fr0 = rdf32(0x8c064e44u);
                                    /* 8c064d48  mov #16,r0 */
                                    /* 8c064d4a  float fpul,fr3 */
                                    /* 8c064d4c  fmul fr3,fr2 */
                                    fr2 = fr2 * ((f32)(s32)fpul);
                                    /* 8c064d4e  fmov.s @(r0,r15),fr3 */
                                    fr3 = rdf32(r15 + 0x10u);
                                    /* 8c064d50  mov.l @r15+,r3 */
                                    r3 = rd32(r15);
                                    r15 += 4u;
                                    /* 8c064d52  fmac fr0,fr2,fr3 */
                                    fr3 = sh4_fmac(fr0, fr2, fr3);
                                    /* 8c064d54  fmov.s @r3,fr2 */
                                    /* 8c064d56  fmul fr3,fr2 */
                                    fr2 = rdf32(r3) * fr3;
                                    /* 8c064d58  fmov.s fr2,@r3 */
                                    wrf32(r3, fr2);
                                }
                                /* 8c064d5a  mov.l @(28,r11),r3 */
                                r3 = rd32(r11 + 28u);
                                /* 8c064d5c  mov r12,r2 */
                                /* 8c064d5e  add #76,r2 */
                                r2 = r12 + 76u;
                                /* 8c064d60  fldi0 fr2 */
                                fr2 = 0.0f;
                                /* 8c064d62  add #80,r3 */
                                r3 += 80u;
                                /* 8c064d64  mov.l @r3,r1 */
                                r1 = rd32(r3);
                                /* 8c064d66  mov.l @(4,r3),r0 */
                                r0 = rd32(r3 + 4u);
                                /* 8c064d68  mov.l r1,@r2 */
                                wr32(r2, r1);
                                /* 8c064d6a  mov.l r0,@(4,r2) */
                                wr32(r2 + 4u, r0);
                                /* 8c064d6c  mov #92,r0 */
                                r0 = 0x5cu;
                                /* 8c064d6e  mov.l @(8,r3),r1 */
                                /* 8c064d70  mov.l r1,@(8,r2) */
                                wr32(r2 + 8u, rd32(r3 + 8u));
                                /* 8c064d72  mov.l @(28,r11),r2 */
                                r2 = rd32(r11 + 28u);
                                /* 8c064d74  fmov.s @(r0,r2),fr3 */
                                /* 8c064d76  fcmp/eq fr2,fr3 */
                                /* 8c064d78  bt 0x8c064df6 */
                                if (rdf32(r2 + 0x5cu) != fr2) {
                                    /* 8c064d7a  mov.l @(28,r11),r1 */
                                    r1 = rd32(r11 + 28u);
                                    /* 8c064d7c  mov r12,r13 */
                                    /* 8c064d7e  fldi1 fr1 */
                                    fr1 = 1.0f;
                                    /* 8c064d80  add #76,r13 */
                                    r13 = r12 + 76u;
                                    /* 8c064d82  fmov.s @(r0,r1),fr3 */
                                    fr3 = rdf32(r0 + r1);
                                    /* 8c064d84  mova @(0x8c064e40),r0 */
                                    /* 8c064d86  fmov.s fr3,@r15 */
                                    wrf32(r15, fr3);
                                    /* 8c064d88  fmov.s @r0,fr3 */
                                    fr3 = rdf32(0x8c064e40u);
                                    /* 8c064d8a  mov #8,r0 */
                                    r0 = 0x8u;
                                    /* 8c064d8c  fmov.s @r15,fr2 */
                                    /* 8c064d8e  fmul fr3,fr2 */
                                    /* 8c064d90  fsub fr2,fr1 */
                                    fr1 = fr1 - (rdf32(r15) * fr3);
                                    /* 8c064d92  jsr @r10; 8c064d94  fmov.s fr1,@(r0,r15) */
                                    wrf32(r0 + r15, fr1);
                                    sh4_set_r(13, r13);
                                    a.rlo[0] = r0;
                                    a.rlo[1] = r1;
                                    a.rlo[2] = r2;
                                    r0 = tc_call(r10, &a);
                                    r10 = sh4_r(10); r13 = sh4_r(13);
                                    /* 8c064d96  lds r0,fpul */
                                    fpul = r0;
                                    /* 8c064d98  mova @(0x8c064e44),r0 */
                                    /* 8c064d9a  fmov.s @r15,fr2 */
                                    fr2 = rdf32(r15);
                                    /* 8c064d9c  fmov.s @r0,fr0 */
                                    fr0 = rdf32(0x8c064e44u);
                                    /* 8c064d9e  mov #8,r0 */
                                    /* 8c064da0  float fpul,fr3 */
                                    /* 8c064da2  fmul fr3,fr2 */
                                    fr2 = fr2 * ((f32)(s32)fpul);
                                    /* 8c064da4  fmov.s @(r0,r15),fr3 */
                                    fr3 = rdf32(r15 + 0x8u);
                                    /* 8c064da6  mov #4,r0 */
                                    /* 8c064da8  add r13,r0 */
                                    r0 = 0x4u + r13;
                                    /* 8c064daa  fmac fr0,fr2,fr3 */
                                    fr3 = sh4_fmac(fr0, fr2, fr3);
                                    /* 8c064dac  fmov.s @r13,fr2 */
                                    /* 8c064dae  fmul fr3,fr2 */
                                    fr2 = rdf32(r13) * fr3;
                                    /* 8c064db0  fmov.s fr2,@r13 */
                                    wrf32(r13, fr2);
                                    /* 8c064db2  jsr @r10; 8c064db4  mov.l r0,@-r15 */
                                    r15 -= 4u;
                                    wr32(r15, r0);
                                    a.rlo[0] = r0;
                                    a.rlo[1] = r1;
                                    a.rlo[2] = r2;
                                    r0 = tc_call(r10, &a);
                                    r10 = sh4_r(10); r13 = sh4_r(13);
                                    /* 8c064db6  lds r0,fpul */
                                    fpul = r0;
                                    /* 8c064db8  mov #4,r0 */
                                    /* 8c064dba  fmov.s @(r0,r15),fr2 */
                                    fr2 = rdf32(r15 + 0x4u);
                                    /* 8c064dbc  mova @(0x8c064e44),r0 */
                                    /* 8c064dbe  fmov.s @r0,fr0 */
                                    fr0 = rdf32(0x8c064e44u);
                                    /* 8c064dc0  mov #12,r0 */
                                    /* 8c064dc2  float fpul,fr3 */
                                    /* 8c064dc4  fmul fr3,fr2 */
                                    fr2 = fr2 * ((f32)(s32)fpul);
                                    /* 8c064dc6  fmov.s @(r0,r15),fr3 */
                                    fr3 = rdf32(r15 + 0xcu);
                                    /* 8c064dc8  mov.l @r15+,r3 */
                                    r3 = rd32(r15);
                                    r15 += 4u;
                                    /* 8c064dca  mov #8,r0 */
                                    /* 8c064dcc  add r13,r0 */
                                    r0 = 0x8u + r13;
                                    /* 8c064dce  fmac fr0,fr2,fr3 */
                                    fr3 = sh4_fmac(fr0, fr2, fr3);
                                    /* 8c064dd0  fmov.s @r3,fr2 */
                                    /* 8c064dd2  fmul fr3,fr2 */
                                    fr2 = rdf32(r3) * fr3;
                                    /* 8c064dd4  fmov.s fr2,@r3 */
                                    wrf32(r3, fr2);
                                    /* 8c064dd6  jsr @r10; 8c064dd8  mov.l r0,@-r15 */
                                    r15 -= 4u;
                                    wr32(r15, r0);
                                    a.rlo[0] = r0;
                                    a.rlo[1] = r1;
                                    a.rlo[2] = r2;
                                    r0 = tc_call(r10, &a);
                                    r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12);
                                    /* 8c064dda  lds r0,fpul */
                                    fpul = r0;
                                    /* 8c064ddc  mov #4,r0 */
                                    /* 8c064dde  fmov.s @(r0,r15),fr2 */
                                    fr2 = rdf32(r15 + 0x4u);
                                    /* 8c064de0  mova @(0x8c064e44),r0 */
                                    /* 8c064de2  fmov.s @r0,fr0 */
                                    fr0 = rdf32(0x8c064e44u);
                                    /* 8c064de4  mov #12,r0 */
                                    /* 8c064de6  float fpul,fr3 */
                                    /* 8c064de8  fmul fr3,fr2 */
                                    fr2 = fr2 * ((f32)(s32)fpul);
                                    /* 8c064dea  fmov.s @(r0,r15),fr3 */
                                    fr3 = rdf32(r15 + 0xcu);
                                    /* 8c064dec  mov.l @r15+,r3 */
                                    r3 = rd32(r15);
                                    r15 += 4u;
                                    /* 8c064dee  fmac fr0,fr2,fr3 */
                                    fr3 = sh4_fmac(fr0, fr2, fr3);
                                    /* 8c064df0  fmov.s @r3,fr2 */
                                    /* 8c064df2  fmul fr3,fr2 */
                                    fr2 = rdf32(r3) * fr3;
                                    /* 8c064df4  fmov.s fr2,@r3 */
                                    wrf32(r3, fr2);
                                }
                                /* 8c064df6  mov.l @r8,r3 */
                                r3 = rd32(r8);
                                /* 8c064df8  mov.l @(4,r8),r2 */
                                r2 = rd32(r8 + 4u);
                                /* 8c064dfa  mov.l r3,@(8,r12) */
                                wr32(r12 + 8u, r3);
                                /* 8c064dfc  mov.l r2,@(12,r12) */
                                wr32(r12 + 12u, r2);
                                /* 8c064dfe  mov.l @(8,r8),r3 */
                                /* 8c064e00  mov.l r3,@(16,r12) */
                                wr32(r12 + 16u, rd32(r8 + 8u));
                                /* 8c064e02  mov.l @r9,r1 */
                                r1 = rd32(r9);
                                /* 8c064e04  mov.l @(4,r9),r0 */
                                r0 = rd32(r9 + 4u);
                                /* 8c064e06  mov.l r1,@(20,r12) */
                                wr32(r12 + 20u, r1);
                                /* 8c064e08  mov.l r0,@(24,r12) */
                                wr32(r12 + 24u, r0);
                                /* 8c064e0a  mov.l @(8,r9),r1 */
                                /* 8c064e0c  mov.l r1,@(28,r12) */
                                wr32(r12 + 28u, rd32(r9 + 8u));
                                /* 8c064e0e  mov.l @r11,r3 */
                                /* 8c064e10  add #1,r3 */
                                r3 = rd32(r11) + 1u;
                                /* 8c064e12  bra 0x8c064e22; 8c064e14  mov.l r3,@r11 */
                                wr32(r11, r3);
                            } else {
                                /* 8c064c88  bra 0x8c064e22; 8c064c8a  nop */
                            }
                        } else {
                            /* 8c064c42  mov.l @r8,r3 */
                            r3 = rd32(r8);
                            /* 8c064c44  mov.l @(4,r8),r2 */
                            r2 = rd32(r8 + 4u);
                            /* 8c064c46  mov.l r3,@(8,r4) */
                            wr32(r4 + 8u, r3);
                            /* 8c064c48  mov.l r2,@(12,r4) */
                            wr32(r4 + 12u, r2);
                            /* 8c064c4a  mov.l @(8,r8),r3 */
                            /* 8c064c4c  mov.l r3,@(16,r4) */
                            wr32(r4 + 16u, rd32(r8 + 8u));
                            /* 8c064c4e  mov.l @r9,r1 */
                            r1 = rd32(r9);
                            /* 8c064c50  mov.l @(4,r9),r0 */
                            r0 = rd32(r9 + 4u);
                            /* 8c064c52  mov.l r1,@(20,r4) */
                            wr32(r4 + 20u, r1);
                            /* 8c064c54  mov.l r0,@(24,r4) */
                            wr32(r4 + 24u, r0);
                            /* 8c064c56  mov.l @(8,r9),r1 */
                            r1 = rd32(r9 + 8u);
                            /* 8c064c58  bra 0x8c064e22; 8c064c5a  mov.l r1,@(28,r4) */
                            wr32(r4 + 28u, r1);
                        }
                    } else {
                        /* 8c064c22  bra 0x8c064e22; 8c064c24  nop */
                    }
                } else {
                    /* 8c064c14  bra 0x8c064e22; 8c064c16  nop */
                }
            } else {
                /* 8c064c06  bra 0x8c064e22; 8c064c08  nop */
            }
        } else {
            /* 8c064bfc  bra 0x8c064e22; 8c064bfe  nop */
        }
    } while (0);
    /* 8c064e22  add #16,r15 */
    r15 += 16u;
    /* 8c064e24  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c064e26  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c064e28  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c064e2a  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c064e2c  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c064e2e  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c064e30  rts; 8c064e32  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
