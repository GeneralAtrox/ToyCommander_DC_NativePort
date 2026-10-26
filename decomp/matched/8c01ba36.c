#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

void fn_8c01ba36(void)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c01ba36  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c01ba38  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c01ba3a  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c01ba3c  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c01ba3e  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c01ba40  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c01ba42  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c01ba44  add #-36,r15 */
    r15 -= 36u;
    /* 8c01ba46  mov.l @(0x8c01ba64),r8 */
    r8 = 0x8c0d5904u;
    /* 8c01ba48  mov #0,r3 */
    r3 = 0x0u;
    /* 8c01ba4a  bra 0x8c01be36; 8c01ba4c  mov.l r3,@(4,r15) */
    wr32(r15 + 4u, r3);
    while ((s32)rd32(r15 + 4u) < (s32)0x4u) {
        /* 8c01be36  mov.l @(4,r15),r1 */
        /* 8c01be38  mov #4,r2 */
        /* 8c01be3a  cmp/ge r2,r1 */
        /* 8c01be3c  bt 0x8c01be42 */
        /* 8c01be3e  bra 0x8c01ba68; 8c01be40  nop */
        /* 8c01ba68  mov.l @r8,r3 */
        /* 8c01ba6a  mov #11,r4 */
        /* 8c01ba6c  tst r4,r3 */
        /* 8c01ba6e  bf 0x8c01ba74 */
        do {
            if ((rd32(r8) & 0xbu) != 0) {
                /* 8c01ba74  mov.w @(0x8c01bb4a),r0 */
                /* 8c01ba76  mov #0,r11 */
                r11 = 0x0u;
                /* 8c01ba78  mov.l @(r0,r8),r3 */
                r3 = rd32(r8 + 0x84u);
                /* 8c01ba7a  mov r3,r2 */
                /* 8c01ba7c  tst r2,r2 */
                t = r3 == 0;
                /* 8c01ba7e  bf/s 0x8c01ba86; 8c01ba80  mov.l r3,@r15 */
                wr32(r15, r3);
                if (!t) {
                    /* 8c01ba86  mov.w @(0x8c01bb4c),r0 */
                    /* 8c01ba88  mov.l @r15,r1 */
                    /* 8c01ba8a  mov.l @(r0,r1),r3 */
                    r3 = rd32(rd32(r15) + 0x10cu);
                    /* 8c01ba8c  mov.w @(0x8c01bb4e),r0 */
                    /* 8c01ba8e  mov r3,r2 */
                    /* 8c01ba90  mov.l r3,@(12,r15) */
                    wr32(r15 + 12u, r3);
                    /* 8c01ba92  mov.l @(r0,r2),r3 */
                    /* 8c01ba94  tst r3,r3 */
                    /* 8c01ba96  bt 0x8c01ba9c */
                    if (rd32(r3 + 0x158u) == 0) {
                        /* 8c01ba9c  mov.w @(0x8c01bb50),r0 */
                        /* 8c01ba9e  mov.w @(0x8c01bb54),r3 */
                        r3 = 0xd8u;
                        /* 8c01baa0  mov.l @(r0,r8),r1 */
                        /* 8c01baa2  mov.w @(0x8c01bb52),r0 */
                        /* 8c01baa4  mov.l r1,@(8,r15) */
                        wr32(r15 + 8u, rd32(r8 + 0x220u));
                        /* 8c01baa6  mov.l @r15,r4 */
                        /* 8c01baa8  mov.w @(0x8c01bb56),r1 */
                        /* 8c01baaa  mov.l @(r0,r4),r4 */
                        r4 = rd32(rd32(r15) + 0x108u);
                        /* 8c01baac  mov.l @r15,r0 */
                        r0 = rd32(r15);
                        /* 8c01baae  mov r4,r13 */
                        /* 8c01bab0  mov.l @(12,r15),r9 */
                        r9 = rd32(r15 + 12u);
                        /* 8c01bab2  mov.l @(r0,r1),r0 */
                        r0 = rd32(r0 + 0x100u);
                        /* 8c01bab4  mov r4,r10 */
                        r10 = r4;
                        /* 8c01bab6  add #84,r13 */
                        r13 = r4 + 84u;
                        /* 8c01bab8  mov.l @r0,r0 */
                        /* 8c01baba  cmp/eq #10,r0 */
                        t = rd32(r0) == 0xau;
                        /* 8c01babc  bf/s 0x8c01bade; 8c01babe  add r3,r9 */
                        r9 += r3;
                        do {
                            if (!t) {
                                /* 8c01bade  mov.w @(0x8c01bb56),r2 */
                                /* 8c01bae0  mov.l @r15,r0 */
                                /* 8c01bae2  mov.l @(r0,r2),r0 */
                                /* 8c01bae4  mov.l @r0,r0 */
                                /* 8c01bae6  cmp/eq #11,r0 */
                                /* 8c01bae8  bf 0x8c01bb68 */
                                if (rd32(rd32(rd32(r15) + 0x100u)) != 0xbu) {
                                    /* 8c01bb68  mov.w @(0x8c01bbd8),r3 */
                                    /* 8c01bb6a  mov.l @r15,r0 */
                                    /* 8c01bb6c  mov.l @(r0,r3),r0 */
                                    /* 8c01bb6e  mov.l @r0,r0 */
                                    /* 8c01bb70  cmp/eq #12,r0 */
                                    /* 8c01bb72  bf 0x8c01bb9c */
                                    if (rd32(rd32(rd32(r15) + 0x100u)) != 0xcu) break;
                                    /* 8c01bb74  mov.w @(0x8c01bbda),r0 */
                                    /* 8c01bb76  mov.l @r15,r4 */
                                    /* 8c01bb78  mov.l @(0x8c01bbe0),r2 */
                                    /* 8c01bb7a  mov.l @(r0,r4),r4 */
                                    /* 8c01bb7c  add #48,r0 */
                                    /* 8c01bb7e  fmov.s @(r0,r4),fr3 */
                                    fr3 = rdf32(rd32(rd32(r15) + 0x108u) + 0x138u);
                                    /* 8c01bb80  mov #16,r0 */
                                    r0 = 0x10u;
                                    /* 8c01bb82  mov r13,r4 */
                                    r4 = r13;
                                    /* 8c01bb84  fmov.s fr3,@(r0,r15) */
                                    wrf32(r0 + r15, fr3);
                                    /* 8c01bb86  jsr @r2; 8c01bb88  add #84,r4 */
                                    r4 += 84u;
                                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                    a.r[0] = r4;
                                    a.r[1] = 0;
                                    a.r[2] = 0;
                                    a.fr[0] = 0;
                                    a.fr[1] = 0;
                                    r0 = tc_call(0x8c0612e4u, &a);
                                    fr0 = u2f(r0);
                                    r9 = sh4_r(9); r10 = sh4_r(10);
                                    /* 8c01bb8a  mov.w @(0x8c01bbdc),r13 */
                                    r13 = 0x1388u;
                                    /* 8c01bb8c  mov #20,r0 */
                                    r0 = 0x14u;
                                    /* 8c01bb8e  mov.l @(0x8c01bbe4),r3 */
                                    /* 8c01bb90  mov r10,r5 */
                                    r5 = r10;
                                    /* 8c01bb92  fmov.s fr0,@(r0,r15) */
                                    wrf32(r0 + r15, fr0);
                                    /* 8c01bb94  mov r13,r6 */
                                    r6 = 0x1388u;
                                    /* 8c01bb96  jsr @r3; 8c01bb98  mov r9,r4 */
                                    r4 = r9;
                                    sh4_set_r(13, r13);
                                    a.r[0] = r9;
                                    a.r[1] = r10;
                                    a.r[2] = 0x1388u;
                                    a.fr[0] = 0;
                                    a.fr[1] = 0;
                                    r0 = tc_call(0x8c034978u, &a);
                                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10);
                                    /* 8c01bb9a  mov r0,r11 */
                                    r11 = r0;
                                    break;
                                }
                                /* 8c01baea  mov.w @(0x8c01bb52),r0 */
                                /* 8c01baec  mov r13,r5 */
                                /* 8c01baee  mov.l @r15,r4 */
                                r4 = rd32(r15);
                                /* 8c01baf0  add #84,r5 */
                                r5 = r13 + 84u;
                                /* 8c01baf2  mov.l @(0x8c01bb60),r12 */
                                r12 = 0x8c0612ccu;
                                /* 8c01baf4  mov.l @(r0,r4),r4 */
                                /* 8c01baf6  add #56,r0 */
                                /* 8c01baf8  fmov.s @(r0,r4),fr3 */
                                fr3 = rdf32(rd32(r4 + 0x108u) + 0x140u);
                                /* 8c01bafa  mov #16,r0 */
                                r0 = 0x10u;
                                /* 8c01bafc  fmov.s fr3,@(r0,r15) */
                                wrf32(r0 + r15, fr3);
                                /* 8c01bafe  jsr @r12; 8c01bb00  mov r9,r4 */
                                r4 = r9;
                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                a.r[0] = r9;
                                a.r[1] = r5;
                                a.r[2] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                r0 = tc_call(0x8c0612ccu, &a);
                                fr0 = u2f(r0);
                                r9 = sh4_r(9); r13 = sh4_r(13);
                                /* 8c01bb02  mov r13,r4 */
                                /* 8c01bb04  add #84,r4 */
                                r4 = r13 + 84u;
                                /* 8c01bb06  mov r9,r5 */
                                /* 8c01bb08  fmov.s @r5+,fr6 */
                                fr6 = rdf32(r9);
                                r5 = r9 + 4u;
                                /* 8c01bb0a  fmov.s @r4+,fr9 */
                                fr9 = rdf32(r4);
                                r4 += 4u;
                                /* 8c01bb0c  mov r15,r7 */
                                /* 8c01bb0e  fmov.s @r5+,fr7 */
                                fr7 = rdf32(r5);
                                r5 += 4u;
                                /* 8c01bb10  add #24,r7 */
                                r7 = r15 + 24u;
                                /* 8c01bb12  fmov.s @r4+,fr8 */
                                fr8 = rdf32(r4);
                                r4 += 4u;
                                /* 8c01bb14  mov r7,r6 */
                                /* 8c01bb16  fmov fr0,fr10 */
                                fr10 = fr0;
                                /* 8c01bb18  add #8,r6 */
                                r6 = r7 + 8u;
                                /* 8c01bb1a  fmov.s @r5,fr4 */
                                fr4 = rdf32(r5);
                                /* 8c01bb1c  fmov.s @r4,fr5 */
                                fr5 = rdf32(r4);
                                /* 8c01bb1e  mov r15,r4 */
                                r4 = r15;
                                /* 8c01bb20  fneg fr10 */
                                /* 8c01bb22  fmov fr10,fr0 */
                                fr0 = (-fr10);
                                /* 8c01bb24  fmac fr0,fr4,fr5 */
                                fr5 = sh4_fmac(fr0, fr4, fr5);
                                /* 8c01bb26  fmac fr0,fr7,fr8 */
                                fr8 = sh4_fmac(fr0, fr7, fr8);
                                /* 8c01bb28  mov.l @(0x8c01bb5c),r2 */
                                /* 8c01bb2a  fmac fr0,fr6,fr9 */
                                fr9 = sh4_fmac(fr0, fr6, fr9);
                                /* 8c01bb2c  fmov.s fr5,@r6 */
                                wrf32(r6, fr5);
                                /* 8c01bb2e  fmov.s fr8,@-r6 */
                                r6 -= 4u;
                                wrf32(r6, fr8);
                                /* 8c01bb30  fmov.s fr9,@r7 */
                                wrf32(r7, fr9);
                                /* 8c01bb32  jsr @r2; 8c01bb34  add #24,r4 */
                                r4 += 24u;
                                a.r[0] = r4;
                                a.r[1] = 0;
                                a.r[2] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                r0 = tc_call(0x8c0612e4u, &a);
                                fr0 = u2f(r0);
                                r9 = sh4_r(9); r10 = sh4_r(10);
                                /* 8c01bb36  mov.w @(0x8c01bb5a),r13 */
                                r13 = 0x2710u;
                                /* 8c01bb38  mov #20,r0 */
                                r0 = 0x14u;
                                /* 8c01bb3a  fmov.s fr0,@(r0,r15) */
                                wrf32(r0 + r15, fr0);
                            } else {
                                /* 8c01bac0  mov.w @(0x8c01bb52),r0 */
                                /* 8c01bac2  mov.l @r15,r4 */
                                /* 8c01bac4  mov.l @(0x8c01bb5c),r3 */
                                /* 8c01bac6  mov.l @(r0,r4),r4 */
                                /* 8c01bac8  add #48,r0 */
                                /* 8c01baca  fmov.s @(r0,r4),fr3 */
                                fr3 = rdf32(rd32(rd32(r15) + 0x108u) + 0x138u);
                                /* 8c01bacc  mov #16,r0 */
                                r0 = 0x10u;
                                /* 8c01bace  mov r13,r4 */
                                r4 = r13;
                                /* 8c01bad0  fmov.s fr3,@(r0,r15) */
                                wrf32(r0 + r15, fr3);
                                /* 8c01bad2  jsr @r3; 8c01bad4  add #84,r4 */
                                r4 += 84u;
                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                a.r[0] = r4;
                                a.r[1] = 0;
                                a.r[2] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                r0 = tc_call(0x8c0612e4u, &a);
                                fr0 = u2f(r0);
                                r9 = sh4_r(9); r10 = sh4_r(10);
                                /* 8c01bad6  mov.w @(0x8c01bb58),r13 */
                                r13 = 0x2ee0u;
                                /* 8c01bad8  mov #20,r0 */
                                r0 = 0x14u;
                                /* 8c01bada  bra 0x8c01bb3c; 8c01badc  fmov.s fr0,@(r0,r15) */
                                wrf32(r0 + r15, fr0);
                            }
                            /* 8c01bb3c  mov.l @(0x8c01bb64),r3 */
                            /* 8c01bb3e  mov r10,r5 */
                            r5 = r10;
                            /* 8c01bb40  mov r13,r6 */
                            r6 = r13;
                            /* 8c01bb42  jsr @r3; 8c01bb44  mov r9,r4 */
                            r4 = r9;
                            sh4_set_r(13, r13);
                            a.r[0] = r9;
                            a.r[1] = r10;
                            a.r[2] = r13;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            r0 = tc_call(0x8c034978u, &a);
                            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10);
                            /* 8c01bb46  bra 0x8c01bb9c; 8c01bb48  mov r0,r11 */
                            r11 = r0;
                        } while (0);
                        /* 8c01bb9c  mov.l @r15,r2 */
                        r2 = rd32(r15);
                        /* 8c01bb9e  mov #100,r0 */
                        /* 8c01bba0  mov #2,r13 */
                        r13 = 0x2u;
                        /* 8c01bba2  mov.l @(r0,r2),r3 */
                        /* 8c01bba4  tst r13,r3 */
                        t = (rd32(r2 + 0x64u) & 0x2u) == 0;
                        /* 8c01bba6  bf/s 0x8c01bbd4; 8c01bba8  mov #1,r12 */
                        r12 = 0x1u;
                        if (!t) {
                            /* 8c01bbd4  bra 0x8c01bbf4; 8c01bbd6  mov.l r12,@(8,r8) */
                            wr32(r8 + 8u, r12);
                        } else {
                            /* 8c01bbaa  mov r11,r0 */
                            /* 8c01bbac  nop */
                            /* 8c01bbae  cmp/eq #1,r0 */
                            /* 8c01bbb0  bf 0x8c01bbf0 */
                            /* 8c01bbb2  mov #16,r0 */
                            /* 8c01bbb4  fldi0 fr3 */
                            /* 8c01bbb6  fmov.s @(r0,r15),fr2 */
                            /* 8c01bbb8  fcmp/eq fr3,fr2 */
                            /* 8c01bbba  bf 0x8c01bbf0 */
                            /* 8c01bbbc  mov #20,r0 */
                            /* 8c01bbbe  fmov.s @(r0,r15),fr1 */
                            /* 8c01bbc0  mova @(0x8c01bbe8),r0 */
                            /* 8c01bbc2  fmov.s @r0,fr0 */
                            /* 8c01bbc4  fabs fr1 */
                            /* 8c01bbc6  fcmp/gt fr1,fr0 */
                            /* 8c01bbc8  bf 0x8c01bbf0 */
                            if (r11 != 0x1u || rdf32(r15 + 0x10u) != (0.0f) || !(rdf32(0x8c01bbe8u) > f_abs(rdf32(r15 + 0x14u)))) {
                                /* 8c01bbf0  mov #0,r2 */
                                /* 8c01bbf2  mov.l r2,@(8,r8) */
                                wr32(r8 + 8u, 0x0u);
                            } else {
                                /* 8c01bbca  mov.l @(0x8c01bbec),r3 */
                                /* 8c01bbcc  jsr @r3; 8c01bbce  mov.l @r15,r4 */
                                r4 = rd32(r15);
                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                a.r[0] = r4;
                                a.r[1] = 0;
                                a.r[2] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                r0 = tc_call(0x8c03b33eu, &a);
                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
                                /* 8c01bbd0  tst r0,r0 */
                                /* 8c01bbd2  bt 0x8c01bbf0 */
                                if (r0 == 0) {
                                    /* 8c01bbf0  mov #0,r2 */
                                    /* 8c01bbf2  mov.l r2,@(8,r8) */
                                    wr32(r8 + 8u, 0x0u);
                                } else {
                                    /* 8c01bbd4  bra 0x8c01bbf4; 8c01bbd6  mov.l r12,@(8,r8) */
                                    wr32(r8 + 8u, r12);
                                }
                            }
                        }
                        /* 8c01bbf4  mov.l @(8,r15),r3 */
                        r3 = rd32(r15 + 8u);
                        /* 8c01bbf6  mov.l @(0x8c01bcbc),r4 */
                        r4 = 0x00020000u;
                        /* 8c01bbf8  mov.l @(12,r3),r2 */
                        r2 = rd32(r3 + 12u);
                        /* 8c01bbfa  mov.l @(0x8c01bcc0),r11 */
                        r11 = 0x8c03d4e4u;
                        /* 8c01bbfc  tst r4,r2 */
                        /* 8c01bbfe  bt 0x8c01bc34 */
                        /* 8c01bc00  mov.l @(8,r8),r0 */
                        /* 8c01bc02  cmp/eq #1,r0 */
                        /* 8c01bc04  bf 0x8c01bc34 */
                        if ((r2 & 0x00020000u) != 0 && rd32(r8 + 8u) == 0x1u) {
                            /* 8c01bc06  jsr @r11; 8c01bc08  mov.l @(4,r15),r4 */
                            r4 = rd32(r15 + 4u);
                            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                            a.r[0] = r4;
                            a.r[1] = r5;
                            a.r[2] = r6;
                            a.fr[0] = fr4;
                            a.fr[1] = fr5;
                            r0 = tc_call(r11, &a);
                            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            /* 8c01bc0a  tst r0,r0 */
                            t = r0 == 0;
                            /* 8c01bc0c  bf/s 0x8c01bc14; 8c01bc0e  mov.l r0,@r15 */
                            wr32(r15, r0);
                            if (t) {
                                /* 8c01bc10  bra 0x8c01be2c; 8c01bc12  nop */
                                break;
                            }
                            /* 8c01bc14  mov.w @(0x8c01bcac),r0 */
                            /* 8c01bc16  mov.l @r15,r2 */
                            /* 8c01bc18  mov.l @(r0,r8),r3 */
                            /* 8c01bc1a  cmp/eq r3,r2 */
                            /* 8c01bc1c  bt 0x8c01bc26 */
                            if (rd32(r15) != rd32(r8 + 0x84u)) {
                                /* 8c01bc1e  mov.w @(0x8c01bcae),r0 */
                                r0 = 0x214u;
                                /* 8c01bc20  mov.l @(0x8c01bcc4),r10 */
                                r10 = 0x8c066e1au;
                                /* 8c01bc22  jsr @r10; 8c01bc24  mov.l @(r0,r8),r4 */
                                r4 = rd32(r0 + r8);
                                sh4_set_r(10, r10);
                                a.r[0] = r4;
                                a.r[1] = 0;
                                a.r[2] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                r0 = tc_call(0x8c066e1au, &a);
                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            }
                            /* 8c01bc26  mov.w @(0x8c01bcac),r0 */
                            /* 8c01bc28  mov.l @r15,r3 */
                            /* 8c01bc2a  mov.l r3,@(r0,r8) */
                            wr32(r8 + 0x84u, rd32(r15));
                            /* 8c01bc2c  mov.w @(0x8c01bcb0),r0 */
                            /* 8c01bc2e  mov.l @r15,r2 */
                            /* 8c01bc30  mov.l @(r0,r2),r3 */
                            /* 8c01bc32  mov.l r3,@(12,r15) */
                            wr32(r15 + 12u, rd32(rd32(r15) + 0x10cu));
                        }
                        /* 8c01bc34  mova @(0x8c01bcc8),r0 */
                        /* 8c01bc36  mov.l @r15,r3 */
                        r3 = rd32(r15);
                        /* 8c01bc38  fmov.s @r0,fr4 */
                        fr4 = rdf32(0x8c01bcc8u);
                        /* 8c01bc3a  mov #100,r0 */
                        /* 8c01bc3c  mov.l @(r0,r3),r2 */
                        r2 = rd32(r3 + 0x64u);
                        /* 8c01bc3e  fldi0 fr5 */
                        fr5 = 0.0f;
                        /* 8c01bc40  tst r13,r2 */
                        t = (r2 & r13) == 0;
                        /* 8c01bc42  bt/s 0x8c01bc4a; 8c01bc44  mov #-1,r6 */
                        r6 = 0xffffffffu;
                        if (t) {
                            /* 8c01bc4a  mov.l @(8,r15),r2 */
                            r2 = rd32(r15 + 8u);
                            /* 8c01bc4c  mov #0,r4 */
                            r4 = 0x0u;
                            /* 8c01bc4e  mov.w @(0x8c01bcb2),r7 */
                            r7 = 0x400u;
                            /* 8c01bc50  mov.l @(8,r2),r3 */
                            /* 8c01bc52  tst r7,r3 */
                            t = (rd32(r2 + 8u) & 0x400u) == 0;
                            /* 8c01bc54  bt/s 0x8c01bc5a; 8c01bc56  mov r4,r5 */
                            r5 = r4;
                            if (!t) {
                                /* 8c01bc58  add #1,r5 */
                                r5 += 1u;
                            }
                            /* 8c01bc5a  mov.l @(8,r15),r3 */
                            r3 = rd32(r15 + 8u);
                            /* 8c01bc5c  mov.w @(0x8c01bcb4),r11 */
                            r11 = 0x800u;
                            /* 8c01bc5e  mov.l @(8,r3),r2 */
                            /* 8c01bc60  tst r11,r2 */
                            /* 8c01bc62  bt 0x8c01bc66 */
                            if ((rd32(r3 + 8u) & 0x800u) != 0) {
                                /* 8c01bc64  add #1,r5 */
                                r5 += 1u;
                            }
                            /* 8c01bc66  mov.l @(8,r15),r2 */
                            r2 = rd32(r15 + 8u);
                            /* 8c01bc68  mov.w @(0x8c01bcb6),r9 */
                            r9 = 0x1000u;
                            /* 8c01bc6a  mov.l @(8,r2),r3 */
                            /* 8c01bc6c  tst r9,r3 */
                            /* 8c01bc6e  bt 0x8c01bc72 */
                            if ((rd32(r2 + 8u) & 0x1000u) != 0) {
                                /* 8c01bc70  add #1,r5 */
                                r5 += 1u;
                            }
                            /* 8c01bc72  mov.l @(8,r15),r3 */
                            r3 = rd32(r15 + 8u);
                            /* 8c01bc74  mov.w @(0x8c01bcb8),r10 */
                            r10 = 0x2000u;
                            /* 8c01bc76  mov.l @(8,r3),r2 */
                            /* 8c01bc78  tst r10,r2 */
                            /* 8c01bc7a  bt 0x8c01bc7e */
                            if ((rd32(r3 + 8u) & 0x2000u) != 0) {
                                /* 8c01bc7c  add #1,r5 */
                                r5 += 1u;
                            }
                            /* 8c01bc7e  mov r5,r0 */
                            /* 8c01bc80  nop */
                            /* 8c01bc82  cmp/eq #1,r0 */
                            /* 8c01bc84  bf 0x8c01bd1a */
                            if (r5 == 0x1u) {
                                /* 8c01bc86  mov.l @(8,r15),r3 */
                                /* 8c01bc88  mov.l @(12,r3),r2 */
                                r2 = rd32(rd32(r15 + 8u) + 12u);
                                /* 8c01bc8a  tst r2,r7 */
                                /* 8c01bc8c  bt 0x8c01bc92 */
                                if ((r7 & r2) == 0) {
                                    /* 8c01bc92  mov.l @(8,r15),r3 */
                                    /* 8c01bc94  mov.l @(12,r3),r2 */
                                    r2 = rd32(rd32(r15 + 8u) + 12u);
                                    /* 8c01bc96  tst r2,r11 */
                                    /* 8c01bc98  bt 0x8c01bc9e */
                                    if ((r11 & r2) == 0) {
                                        /* 8c01bc9e  mov.l @(8,r15),r3 */
                                        /* 8c01bca0  mov.l @(12,r3),r2 */
                                        r2 = rd32(rd32(r15 + 8u) + 12u);
                                        /* 8c01bca2  tst r2,r9 */
                                        /* 8c01bca4  bt 0x8c01bccc */
                                        if ((r9 & r2) == 0) {
                                            /* 8c01bccc  mov.l @(8,r15),r3 */
                                            /* 8c01bcce  mov.l @(12,r3),r2 */
                                            r2 = rd32(rd32(r15 + 8u) + 12u);
                                            /* 8c01bcd0  tst r2,r10 */
                                            /* 8c01bcd2  bt 0x8c01bcd6 */
                                            if ((r10 & r2) != 0) {
                                                /* 8c01bcd4  mov #4,r4 */
                                                r4 = 0x4u;
                                            }
                                        } else {
                                            /* 8c01bca6  mov #3,r5 */
                                            r5 = 0x3u;
                                            /* 8c01bca8  bra 0x8c01bcd6; 8c01bcaa  mov r5,r4 */
                                            r4 = r5;
                                        }
                                    } else {
                                        /* 8c01bc9a  bra 0x8c01bcd6; 8c01bc9c  mov r13,r4 */
                                        r4 = r13;
                                    }
                                } else {
                                    /* 8c01bc8e  bra 0x8c01bcd6; 8c01bc90  mov r12,r4 */
                                    r4 = r12;
                                }
                                /* 8c01bcd6  tst r4,r4 */
                                /* 8c01bcd8  bt 0x8c01bd1a */
                                if (r4 != 0) {
                                    /* 8c01bcda  mov.w @(0x8c01bd9c),r0 */
                                    /* 8c01bcdc  mov #0,r3 */
                                    /* 8c01bcde  mov.l r3,@(r0,r8) */
                                    wr32(r8 + 0x23cu, 0x0u);
                                    /* 8c01bce0  add #4,r0 */
                                    /* 8c01bce2  mov.l r6,@(r0,r8) */
                                    wr32(r8 + 0x240u, r6);
                                    /* 8c01bce4  add #20,r0 */
                                    r0 = 0x254u;
                                    /* 8c01bce6  fmov.s fr5,@(r0,r8) */
                                    wrf32(r0 + r8, fr5);
                                    /* 8c01bce8  add #-8,r0 */
                                    r0 = 0x24cu;
                                    /* 8c01bcea  fmov.s fr4,@(r0,r8) */
                                    wrf32(r0 + r8, fr4);
                                    /* 8c01bcec  mov.w @(0x8c01bd9e),r0 */
                                    /* 8c01bcee  mov.l @(12,r15),r3 */
                                    /* 8c01bcf0  mov.l @(r0,r3),r2 */
                                    r2 = rd32(rd32(r15 + 12u) + 0x2b4u);
                                    /* 8c01bcf2  cmp/eq r4,r2 */
                                    /* 8c01bcf4  bf 0x8c01bd14 */
                                    if (r2 != r4) {
                                        /* 8c01bd14  mov.w @(0x8c01bd9e),r0 */
                                        /* 8c01bd16  mov.l @(12,r15),r1 */
                                        /* 8c01bd18  mov.l r4,@(r0,r1) */
                                        wr32(rd32(r15 + 12u) + 0x2b4u, r4);
                                    } else {
                                        /* 8c01bcf6  mov.w @(0x8c01bda0),r0 */
                                        /* 8c01bcf8  mov.l @(12,r15),r1 */
                                        /* 8c01bcfa  mov.l @(r0,r1),r3 */
                                        r3 = rd32(rd32(r15 + 12u) + 0x2b8u);
                                        /* 8c01bcfc  cmp/ge r13,r3 */
                                        /* 8c01bcfe  bt 0x8c01bd0a */
                                        if ((s32)r3 >= (s32)r13) {
                                            /* 8c01bd0a  mov.w @(0x8c01bda0),r0 */
                                            r0 = 0x2b8u;
                                            /* 8c01bd0c  mov #0,r3 */
                                            r3 = 0x0u;
                                            /* 8c01bd0e  mov.l @(12,r15),r1 */
                                            r1 = rd32(r15 + 12u);
                                        } else {
                                            /* 8c01bd00  mov.w @(0x8c01bda0),r0 */
                                            r0 = 0x2b8u;
                                            /* 8c01bd02  mov.l @(12,r15),r1 */
                                            r1 = rd32(r15 + 12u);
                                            /* 8c01bd04  mov.l @(r0,r1),r3 */
                                            r3 = rd32(r1 + 0x2b8u);
                                            /* 8c01bd06  bra 0x8c01bd10; 8c01bd08  add #1,r3 */
                                            r3 += 1u;
                                        }
                                        /* 8c01bd10  bra 0x8c01bd1a; 8c01bd12  mov.l r3,@(r0,r1) */
                                        wr32(r0 + r1, r3);
                                    }
                                }
                            }
                            /* 8c01bd1a  mov.l @(0x8c01bda8),r13 */
                            r13 = 0x8c03b8bau;
                            /* 8c01bd1c  jsr @r13; 8c01bd1e  mov.l @r15,r4 */
                            r4 = rd32(r15);
                            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                            a.r[0] = r4;
                            a.r[1] = 0;
                            a.r[2] = 0;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            r0 = tc_call(0x8c03b8bau, &a);
                            /* 8c01bd20  tst r0,r0 */
                            /* 8c01bd22  bt 0x8c01bd2e */
                            if (r0 == 0) {
                                /* 8c01bd2e  mov.l @(8,r15),r3 */
                                r3 = rd32(r15 + 8u);
                                /* 8c01bd30  mov.l @(0x8c01bdac),r4 */
                                r4 = 0x8000u;
                                /* 8c01bd32  mov.l @(12,r3),r2 */
                                /* 8c01bd34  tst r4,r2 */
                                /* 8c01bd36  bt 0x8c01bd3e */
                                if ((rd32(r3 + 12u) & 0x8000u) != 0) {
                                    /* 8c01bd38  mov.l @(0x8c01bdb0),r13 */
                                    r13 = 0x8c03d738u;
                                    /* 8c01bd3a  jsr @r13; 8c01bd3c  mov.l @(4,r15),r4 */
                                    r4 = rd32(r15 + 4u);
                                    sh4_set_r(13, r13);
                                    a.r[0] = r4;
                                    a.r[1] = 0;
                                    a.r[2] = 0;
                                    a.fr[0] = 0;
                                    a.fr[1] = 0;
                                    r0 = tc_call(0x8c03d738u, &a);
                                }
                                /* 8c01bd3e  mov.l @r15,r5 */
                                r5 = rd32(r15);
                                /* 8c01bd40  bsr 0x8c01add8; 8c01bd42  mov.l @(4,r15),r4 */
                                r4 = rd32(r15 + 4u);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.r[2] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                r0 = tc_call(0x8c01add8u, &a);
                                /* 8c01bd44  mov.l @r15,r5 */
                                r5 = rd32(r15);
                                /* 8c01bd46  bsr 0x8c01af38; 8c01bd48  mov.l @(4,r15),r4 */
                                r4 = rd32(r15 + 4u);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.r[2] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                r0 = tc_call(0x8c01af38u, &a);
                                r8 = sh4_r(8);
                            } else {
                                /* 8c01bd24  mov.l @r15,r5 */
                                r5 = rd32(r15);
                                /* 8c01bd26  bsr 0x8c01b900; 8c01bd28  mov.l @(4,r15),r4 */
                                r4 = rd32(r15 + 4u);
                                a.r[0] = r4;
                                a.r[1] = 0;
                                a.r[2] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                r0 = tc_call(0x8c01b900u, &a);
                                r8 = sh4_r(8);
                                /* 8c01bd2a  bra 0x8c01bd4a; 8c01bd2c  nop */
                            }
                            /* 8c01bd4a  mov.w @(0x8c01bda2),r0 */
                            /* 8c01bd4c  mov.l @(0x8c01bdb4),r3 */
                            /* 8c01bd4e  mov.l @(r0,r8),r13 */
                            r13 = rd32(r8 + 0x210u);
                            /* 8c01bd50  mov r13,r5 */
                            /* 8c01bd52  mov r13,r4 */
                            r4 = r13;
                            /* 8c01bd54  add #16,r5 */
                            r5 = r13 + 16u;
                            /* 8c01bd56  jsr @r3; 8c01bd58  add #12,r4 */
                            r4 += 12u;
                            sh4_set_r(13, r13);
                            a.r[0] = r4;
                            a.r[1] = r5;
                            a.r[2] = 0;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            r0 = tc_call(0x8c01ac9au, &a);
                            r8 = sh4_r(8);
                            /* 8c01bd5a  mov.w @(0x8c01bda2),r0 */
                            /* 8c01bd5c  mov.l @(0x8c01bdb8),r3 */
                            /* 8c01bd5e  mov.l @(r0,r8),r13 */
                            r13 = rd32(r8 + 0x210u);
                            /* 8c01bd60  mov r13,r5 */
                            /* 8c01bd62  mov r13,r4 */
                            r4 = r13;
                            /* 8c01bd64  add #16,r5 */
                            r5 = r13 + 16u;
                            /* 8c01bd66  jsr @r3; 8c01bd68  add #12,r4 */
                            r4 += 12u;
                            sh4_set_r(13, r13);
                            a.r[0] = r4;
                            a.r[1] = r5;
                            a.r[2] = 0;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            r0 = tc_call(0x8c01ac18u, &a);
                            r8 = sh4_r(8); r12 = sh4_r(12); r13 = sh4_r(13);
                            /* 8c01bd6a  mov.w @(0x8c01bda4),r0 */
                            /* 8c01bd6c  mov.l @(r0,r8),r0 */
                            r0 = rd32(r8 + 0x88u);
                            /* 8c01bd6e  cmp/eq #1,r0 */
                            /* 8c01bd70  bt 0x8c01bd7e */
                            if (r0 == 0x1u) {
                                /* 8c01bd7e  mov.l @r15,r5 */
                                r5 = rd32(r15);
                                /* 8c01bd80  bsr 0x8c01b21c; 8c01bd82  mov.l @(4,r15),r4 */
                                r4 = rd32(r15 + 4u);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.r[2] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                r0 = tc_call(0x8c01b21cu, &a);
                                r8 = sh4_r(8); r12 = sh4_r(12); r13 = sh4_r(13);
                                /* 8c01bd84  bra 0x8c01be2c; 8c01bd86  nop */
                            } else {
                                /* 8c01bd72  cmp/eq #2,r0 */
                                /* 8c01bd74  bt 0x8c01bd88 */
                                if (r0 == 0x2u) {
                                    /* 8c01bd88  mov.l @r15,r5 */
                                    r5 = rd32(r15);
                                    /* 8c01bd8a  bsr 0x8c01b460; 8c01bd8c  mov.l @(4,r15),r4 */
                                    r4 = rd32(r15 + 4u);
                                    a.r[0] = r4;
                                    a.r[1] = r5;
                                    a.r[2] = 0;
                                    a.fr[0] = 0;
                                    a.fr[1] = 0;
                                    r0 = tc_call(0x8c01b460u, &a);
                                    r8 = sh4_r(8); r12 = sh4_r(12); r13 = sh4_r(13);
                                    /* 8c01bd8e  bra 0x8c01be2c; 8c01bd90  nop */
                                } else {
                                    /* 8c01bd76  cmp/eq #3,r0 */
                                    /* 8c01bd78  bt 0x8c01bd92 */
                                    if (r0 == 0x3u) {
                                        /* 8c01bd92  mov.l @r15,r5 */
                                        r5 = rd32(r15);
                                        /* 8c01bd94  bsr 0x8c01b6d4; 8c01bd96  mov.l @(4,r15),r4 */
                                        r4 = rd32(r15 + 4u);
                                        a.r[0] = r4;
                                        a.r[1] = r5;
                                        a.r[2] = 0;
                                        a.fr[0] = 0;
                                        a.fr[1] = 0;
                                        r0 = tc_call(0x8c01b6d4u, &a);
                                        r8 = sh4_r(8); r12 = sh4_r(12); r13 = sh4_r(13);
                                        /* 8c01bd98  bra 0x8c01be2c; 8c01bd9a  nop */
                                    } else {
                                        /* 8c01bd7a  bra 0x8c01be2c; 8c01bd7c  nop */
                                    }
                                }
                            }
                        } else {
                            /* 8c01bc46  bra 0x8c01bdbc; 8c01bc48  nop */
                            /* 8c01bdbc  mov.w @(0x8c01be54),r0 */
                            r0 = 0x224u;
                            /* 8c01bdbe  mov.l @(0x8c01be60),r13 */
                            r13 = 0x8c0a76c4u;
                            /* 8c01bdc0  mov.l @(r0,r8),r2 */
                            /* 8c01bdc2  tst r2,r2 */
                            /* 8c01bdc4  bf 0x8c01bdfe */
                            if (rd32(r8 + 0x224u) != 0) {
                                /* 8c01bdfe  mov.l @(r0,r8),r3 */
                                r3 = rd32(r0 + r8);
                                /* 8c01be00  mov.w @(0x8c01be5a),r4 */
                                r4 = 0xdacu;
                                /* 8c01be02  mov.l @r13,r2 */
                                r2 = rd32(r13);
                                /* 8c01be04  add r4,r3 */
                                r3 += 0xdacu;
                                /* 8c01be06  cmp/hi r3,r2 */
                                /* 8c01be08  bf 0x8c01be2c */
                                if (r2 > r3) {
                                    /* 8c01be0a  jsr @r11; 8c01be0c  mov.l @(4,r15),r4 */
                                    r4 = rd32(r15 + 4u);
                                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                    a.r[0] = r4;
                                    a.r[1] = r5;
                                    a.r[2] = r6;
                                    a.fr[0] = fr4;
                                    a.fr[1] = fr5;
                                    r0 = tc_call(r11, &a);
                                    r8 = sh4_r(8); r12 = sh4_r(12); r13 = sh4_r(13);
                                    /* 8c01be0e  mov r0,r4 */
                                    r4 = r0;
                                    /* 8c01be10  tst r4,r4 */
                                    /* 8c01be12  bt 0x8c01be2c */
                                    if (r0 != 0) {
                                        /* 8c01be14  mov.l @r15,r2 */
                                        /* 8c01be16  cmp/eq r2,r4 */
                                        /* 8c01be18  bf 0x8c01be22 */
                                        if (r4 != rd32(r15)) {
                                            /* 8c01be22  mov.w @(0x8c01be54),r0 */
                                            /* 8c01be24  mov #0,r2 */
                                            /* 8c01be26  mov.l r2,@(r0,r8) */
                                            wr32(r8 + 0x224u, 0x0u);
                                            /* 8c01be28  mov.w @(0x8c01be5c),r0 */
                                            /* 8c01be2a  mov.l r4,@(r0,r8) */
                                            wr32(r8 + 0x84u, r4);
                                        } else {
                                            /* 8c01be1a  mov.w @(0x8c01be54),r0 */
                                            r0 = 0x224u;
                                            /* 8c01be1c  mov.l @r13,r1 */
                                            r1 = rd32(r13);
                                            /* 8c01be1e  bra 0x8c01be2c; 8c01be20  mov.l r1,@(r0,r8) */
                                            wr32(r0 + r8, r1);
                                        }
                                    }
                                }
                            } else {
                                /* 8c01bdc6  mov.w @(0x8c01be56),r0 */
                                /* 8c01bdc8  mov.l @(12,r15),r3 */
                                /* 8c01bdca  mov.l @(r0,r3),r2 */
                                /* 8c01bdcc  tst r2,r2 */
                                t = rd32(rd32(r15 + 12u) + 0x2b8u) == 0;
                                /* 8c01bdce  bf/s 0x8c01bdd8; 8c01bdd0  mov #0,r3 */
                                r3 = 0x0u;
                                if (t) {
                                    /* 8c01bdd2  mov.w @(0x8c01be56),r0 */
                                    /* 8c01bdd4  mov.l @(12,r15),r2 */
                                    /* 8c01bdd6  mov.l r12,@(r0,r2) */
                                    wr32(rd32(r15 + 12u) + 0x2b8u, r12);
                                }
                                /* 8c01bdd8  mov.w @(0x8c01be58),r0 */
                                /* 8c01bdda  mov #0,r2 */
                                /* 8c01bddc  mov.l r3,@(r0,r8) */
                                wr32(r8 + 0x23cu, r3);
                                /* 8c01bdde  add #4,r0 */
                                /* 8c01bde0  mov.l r6,@(r0,r8) */
                                wr32(r8 + 0x240u, r6);
                                /* 8c01bde2  add #20,r0 */
                                r0 = 0x254u;
                                /* 8c01bde4  fmov.s fr5,@(r0,r8) */
                                wrf32(r0 + r8, fr5);
                                /* 8c01bde6  add #-8,r0 */
                                r0 = 0x24cu;
                                /* 8c01bde8  fmov.s fr4,@(r0,r8) */
                                wrf32(r0 + r8, fr4);
                                /* 8c01bdea  add #-40,r0 */
                                /* 8c01bdec  mov.l @r13,r3 */
                                /* 8c01bdee  mov.l r3,@(r0,r8) */
                                wr32(r8 + 0x224u, rd32(r13));
                                /* 8c01bdf0  add #12,r0 */
                                /* 8c01bdf2  mov.l r2,@(r0,r8) */
                                wr32(r8 + 0x230u, 0x0u);
                                /* 8c01bdf4  add #8,r0 */
                                /* 8c01bdf6  mov.l r2,@(r0,r8) */
                                wr32(r8 + 0x238u, 0x0u);
                                /* 8c01bdf8  mov r2,r3 */
                                /* 8c01bdfa  bra 0x8c01be2c; 8c01bdfc  nop */
                            }
                        }
                    } else {
                        /* 8c01ba98  bra 0x8c01be2c; 8c01ba9a  nop */
                    }
                } else {
                    /* 8c01ba82  bra 0x8c01be2c; 8c01ba84  nop */
                }
            } else {
                /* 8c01ba70  bra 0x8c01be2c; 8c01ba72  nop */
            }
        } while (0);
        /* 8c01be2c  mov.l @(4,r15),r2 */
        /* 8c01be2e  mov.w @(0x8c01be5e),r3 */
        /* 8c01be30  add #1,r2 */
        r2 = rd32(r15 + 4u) + 1u;
        /* 8c01be32  add r3,r8 */
        r8 += 0x26cu;
        /* 8c01be34  mov.l r2,@(4,r15) */
        wr32(r15 + 4u, r2);
    }
    /* 8c01be42  add #36,r15 */
    r15 += 36u;
    /* 8c01be44  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c01be46  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c01be48  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c01be4a  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c01be4c  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c01be4e  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c01be50  rts; 8c01be52  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
