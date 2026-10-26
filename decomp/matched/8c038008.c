#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c038008(u32 param_2)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, macl = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)macl; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c038008  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c03800a  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c03800c  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c03800e  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c038010  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c038012  mov #0,r9 */
    r9 = 0x0u;
    /* 8c038014  mov.w @(0x8c03811e),r0 */
    /* 8c038016  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c038018  mov r4,r8 */
    r8 = r4;
    /* 8c03801a  mov.w @(0x8c038120),r3 */
    /* 8c03801c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c03801e  mov.l @(r0,r8),r12 */
    r12 = rd32(r4 + 0x108u);
    /* 8c038020  mov #100,r0 */
    /* 8c038022  mov.l @(r0,r8),r2 */
    r2 = rd32(r4 + 0x64u);
    /* 8c038024  mov.l @(0x8c038128),r10 */
    r10 = 0x8c0fc3a8u;
    /* 8c038026  mov.l @(0x8c03812c),r11 */
    r11 = 0x8c0fc3acu;
    /* 8c038028  tst r3,r2 */
    t = (r2 & 0x4000u) == 0;
    /* 8c03802a  bt/s 0x8c03808c; 8c03802c  mov r9,r13 */
    r13 = r9;
    if (!t) {
        /* 8c03802e  mov.l @(0x8c038130),r2 */
        /* 8c038030  mov.l @r2,r4 */
        r4 = rd32(0x8c0a76c4u);
        /* 8c038032  lds r4,fpul */
        fpul = r4;
        /* 8c038034  cmp/pz r4 */
        t = (s32)r4 >= 0;
        /* 8c038036  bt/s 0x8c038042; 8c038038  float fpul,fr3 */
        fr3 = (f32)(s32)fpul;
        if (!t) {
            /* 8c03803a  mov.l @(0x8c038134),r1 */
            /* 8c03803c  lds r1,fpul */
            /* 8c03803e  fsts fpul,fr2 */
            /* 8c038040  fadd fr2,fr3 */
            fr3 = fr3 + u2f(0x4f800000u);
        }
        /* 8c038042  mov.l @r8,r0 */
        r0 = rd32(r8);
        /* 8c038044  lds r0,fpul */
        fpul = r0;
        /* 8c038046  cmp/pz r0 */
        t = (s32)r0 >= 0;
        /* 8c038048  bt/s 0x8c038054; 8c03804a  float fpul,fr2 */
        fr2 = (f32)(s32)fpul;
        if (!t) {
            /* 8c03804c  mov.l @(0x8c038134),r1 */
            /* 8c03804e  lds r1,fpul */
            /* 8c038050  fsts fpul,fr1 */
            /* 8c038052  fadd fr1,fr2 */
            fr2 = fr2 + u2f(0x4f800000u);
        }
        /* 8c038054  mova @(0x8c038138),r0 */
        /* 8c038056  fmov.s @r0,fr1 */
        /* 8c038058  fadd fr1,fr2 */
        fr2 = fr2 + rdf32(0x8c038138u);
        /* 8c03805a  fcmp/gt fr2,fr3 */
        /* 8c03805c  bt 0x8c03808c */
        if (!(fr3 > fr2)) {
            /* 8c03805e  mov.l @r8,r0 */
            r0 = rd32(r8);
            /* 8c038060  sub r0,r4 */
            r4 -= r0;
            /* 8c038062  lds r4,fpul */
            fpul = r4;
            /* 8c038064  cmp/pz r4 */
            t = (s32)r4 >= 0;
            /* 8c038066  bt/s 0x8c038072; 8c038068  float fpul,fr3 */
            fr3 = (f32)(s32)fpul;
            if (!t) {
                /* 8c03806a  mov.l @(0x8c038134),r1 */
                /* 8c03806c  lds r1,fpul */
                /* 8c03806e  fsts fpul,fr2 */
                /* 8c038070  fadd fr2,fr3 */
                fr3 = fr3 + u2f(0x4f800000u);
            }
            /* 8c038072  mova @(0x8c03813c),r0 */
            /* 8c038074  fldi1 fr0 */
            fr0 = 1.0f;
            /* 8c038076  fmov.s @r0,fr2 */
            fr2 = rdf32(0x8c03813cu);
            /* 8c038078  mova @(0x8c038140),r0 */
            /* 8c03807a  fmov.s @r0,fr1 */
            fr1 = rdf32(0x8c038140u);
            /* 8c03807c  mov #1,r13 */
            r13 = 0x1u;
            /* 8c03807e  fmul fr2,fr3 */
            /* 8c038080  mov.l @(0x8c038144),r1 */
            /* 8c038082  fneg fr3 */
            /* 8c038084  fadd fr0,fr3 */
            /* 8c038086  fmul fr1,fr3 */
            fr3 = ((-(fr3 * fr2)) + fr0) * fr1;
            /* 8c038088  fmov.s fr3,@r11 */
            wrf32(r11, fr3);
            /* 8c03808a  mov.l r1,@r10 */
            wr32(r10, 0x8c0d5520u);
        }
    }
    /* 8c03808c  mov.l @(52,r12),r3 */
    /* 8c03808e  tst r3,r3 */
    /* 8c038090  bf 0x8c038096 */
    do {
        if (rd32(r12 + 52u) != 0) {
            /* 8c038096  mov #100,r0 */
            /* 8c038098  mov.l @(r0,r8),r0 */
            /* 8c03809a  tst #0x08,r0 */
            /* 8c03809c  bf 0x8c0380a2 */
            if ((rd32(r8 + 0x64u) & 0x08u) != 0) {
                /* 8c0380a2  mov #100,r0 */
                /* 8c0380a4  mov.l @(r0,r8),r0 */
                /* 8c0380a6  tst #0x20,r0 */
                /* 8c0380a8  bt 0x8c0380e0 */
                if ((rd32(r8 + 0x64u) & 0x20u) != 0) {
                    /* 8c0380aa  mov.w @(0x8c038122),r0 */
                    /* 8c0380ac  mov.l @(r0,r8),r4 */
                    /* 8c0380ae  add #8,r0 */
                    /* 8c0380b0  mov.l @(r0,r4),r3 */
                    r3 = rd32(rd32(r8 + 0x10cu) + 0x114u);
                    /* 8c0380b2  tst r3,r3 */
                    /* 8c0380b4  bt 0x8c0380e0 */
                    if (r3 != 0) {
                        /* 8c0380b6  mov.l @(0x8c038148),r3 */
                        /* 8c0380b8  jsr @r3; 8c0380ba  mov r8,r4 */
                        r4 = r8;
                        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = r8;
                        a.r[1] = 0;
                        r0 = tc_call(0x8c040000u, &a);
                        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c0380bc  tst r0,r0 */
                        /* 8c0380be  bt 0x8c0380e0 */
                        if (r0 != 0) {
                            /* 8c0380c0  mov.l @(0x8c038130),r1 */
                            /* 8c0380c2  mov #1,r13 */
                            r13 = 0x1u;
                            /* 8c0380c4  mov.l @(0x8c03814c),r3 */
                            /* 8c0380c6  mov.l r3,@r10 */
                            wr32(r10, 0x8c0d5554u);
                            /* 8c0380c8  mov #100,r3 */
                            /* 8c0380ca  mov.l @r1,r2 */
                            /* 8c0380cc  mov.l @(0x8c038150),r1 */
                            /* 8c0380ce  mul.l r3,r2 */
                            macl = rd32(0x8c0a76c4u) * 0x64u;
                            /* 8c0380d0  jsr @r1; 8c0380d2  sts macl,r4 */
                            r4 = macl;
                            sh4_set_r(13, r13);
                            a.r[0] = r4;
                            a.r[1] = 0;
                            r0 = tc_call(0x8c0611c8u, &a);
                            fr0 = u2f(r0);
                            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            /* 8c0380d4  mova @(0x8c038154),r0 */
                            /* 8c0380d6  fmov fr0,fr3 */
                            fr3 = fr0;
                            /* 8c0380d8  fmov.s @r0,fr2 */
                            fr2 = rdf32(0x8c038154u);
                            /* 8c0380da  fmov fr2,fr0 */
                            /* 8c0380dc  fmac fr0,fr3,fr2 */
                            fr2 = sh4_fmac(fr2, fr3, fr2);
                            /* 8c0380de  fmov.s fr2,@r11 */
                            wrf32(r11, fr2);
                        }
                    }
                }
                /* 8c0380e0  mov.l @(0x8c038158),r3 */
                /* 8c0380e2  mov r8,r5 */
                /* 8c0380e4  add #4,r5 */
                r5 = r8 + 4u;
                /* 8c0380e6  jsr @r3; 8c0380e8  mov r12,r4 */
                r4 = r12;
                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r12;
                a.r[1] = r5;
                r0 = tc_call(0x8c039320u, &a);
                r12 = sh4_r(12);
                /* 8c0380ea  mov.l @(0x8c03815c),r2 */
                /* 8c0380ec  jsr @r2; 8c0380ee  mov r12,r4 */
                r4 = r12;
                a.r[0] = r12;
                a.r[1] = 0;
                r0 = tc_call(0x8c060578u, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                /* 8c0380f0  tst r0,r0 */
                /* 8c0380f2  bf 0x8c0380f8 */
                if (r0 != 0) {
                    /* 8c0380f8  mov.l @(0x8c038160),r2 */
                    /* 8c0380fa  mov r8,r4 */
                    r4 = r8;
                    /* 8c0380fc  jsr @r2; 8c0380fe  add #4,r4 */
                    r4 += 4u;
                    a.r[0] = r4;
                    a.r[1] = 0;
                    r0 = tc_call(0x8c038e72u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c038100  tst r0,r0 */
                    /* 8c038102  bf 0x8c038108 */
                    if (r0 != 0) {
                        /* 8c038108  mov #100,r0 */
                        r0 = 0x64u;
                        /* 8c03810a  mov.l @(0x8c038164),r3 */
                        /* 8c03810c  mov.l @(r0,r8),r4 */
                        r4 = rd32(r8 + 0x64u);
                        /* 8c03810e  tst r4,r3 */
                        /* 8c038110  bt 0x8c038180 */
                        /* 8c038112  mov.w @(0x8c038124),r1 */
                        /* 8c038114  tst r4,r1 */
                        /* 8c038116  bf 0x8c038180 */
                        if ((0x01000000u & r4) != 0 && (0x80u & r4) == 0) {
                            /* 8c038118  tst r13,r13 */
                            t = r13 == 0;
                            /* 8c03811a  bra 0x8c038168; 8c03811c  nop */
                            /* 8c038168  bf 0x8c038180 */
                            if (t) {
                                /* 8c03816a  mov.w @(0x8c03825e),r0 */
                                /* 8c03816c  mov.l @(r0,r8),r4 */
                                /* 8c03816e  add #-128,r0 */
                                /* 8c038170  mov.l @(r0,r4),r3 */
                                /* 8c038172  tst r3,r3 */
                                /* 8c038174  mov.l @(0x8c038268),r3 */
                                /* 8c038176  movt r5 */
                                r5 = (rd32(rd32(r8 + 0x10cu) + 0x8cu) == 0);
                                /* 8c038178  jsr @r3; 8c03817a  mov r12,r4 */
                                r4 = r12;
                                a.r[0] = r12;
                                a.r[1] = r5;
                                r0 = tc_call(0x8c05d386u, &a);
                                r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                                /* 8c03817c  bra 0x8c03822e; 8c03817e  nop */
                                break;
                            }
                        }
                        /* 8c038180  mov.l @(r0,r8),r0 */
                        /* 8c038182  tst #0x10,r0 */
                        /* 8c038184  bt 0x8c03819e */
                        if ((rd32(r0 + r8) & 0x10u) == 0) {
                            /* 8c03819e  mov.l @(0x8c03826c),r2 */
                            /* 8c0381a0  jsr @r2; 8c0381a2  mov #0,r4 */
                            r4 = 0x0u;
                            a.r[0] = 0x0u;
                            a.r[1] = 0;
                            r0 = tc_call(0x8c053f54u, &a);
                            /* 8c0381a4  mov.l @(0x8c038270),r3 */
                            /* 8c0381a6  jsr @r3; 8c0381a8  nop */
                            a.r[0] = 0;
                            a.r[1] = 0;
                            r0 = tc_call(0x8c025ca0u, &a);
                            r8 = sh4_r(8);
                            /* 8c0381aa  mov.l @(0x8c038278),r2 */
                            /* 8c0381ac  mov.w @(0x8c038260),r4 */
                            r4 = 0xa4u;
                            /* 8c0381ae  jsr @r2; 8c0381b0  add r8,r4 */
                            r4 += r8;
                            a.r[0] = r4;
                            a.r[1] = 0;
                            r0 = tc_call(0x8c045d54u, &a);
                            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            /* 8c0381b2  mov.w @(0x8c03825e),r0 */
                            /* 8c0381b4  mov.l @(0x8c03827c),r3 */
                            /* 8c0381b6  mov.l @(r0,r8),r6 */
                            r6 = rd32(r8 + 0x10cu);
                            /* 8c0381b8  mov #100,r0 */
                            /* 8c0381ba  mov.l @(r0,r8),r2 */
                            /* 8c0381bc  tst r3,r2 */
                            /* 8c0381be  bt 0x8c0381fc */
                            if ((rd32(r8 + 0x64u) & 0x00040000u) != 0) {
                                /* 8c0381c0  mov.w @(0x8c038262),r0 */
                                /* 8c0381c2  mov #1,r13 */
                                r13 = 0x1u;
                                /* 8c0381c4  mov.l @(0x8c038280),r5 */
                                r5 = 0x8c0d5588u;
                                /* 8c0381c6  fmov.s @(r0,r6),fr6 */
                                fr6 = rdf32(r6 + 0x9cu);
                                /* 8c0381c8  add #-4,r0 */
                                /* 8c0381ca  fmov.s @(r0,r6),fr4 */
                                fr4 = rdf32(r6 + 0x98u);
                                /* 8c0381cc  add #-4,r0 */
                                /* 8c0381ce  fmov.s @(r0,r6),fr5 */
                                fr5 = rdf32(r6 + 0x94u);
                                /* 8c0381d0  mov r5,r7 */
                                /* 8c0381d2  mov.w @(0x8c038264),r0 */
                                /* 8c0381d4  add #4,r7 */
                                r7 = 0x8c0d558cu;
                                /* 8c0381d6  mov r7,r4 */
                                /* 8c0381d8  add #8,r4 */
                                r4 = 0x8c0d5594u;
                                /* 8c0381da  fmov.s fr6,@r4 */
                                wrf32(r4, fr6);
                                /* 8c0381dc  fmov.s fr4,@-r4 */
                                r4 = 0x8c0d5590u;
                                wrf32(r4, fr4);
                                /* 8c0381de  fmov.s fr5,@r7 */
                                wrf32(r7, fr5);
                                /* 8c0381e0  mov.l @(4,r5),r3 */
                                r3 = rd32(0x8c0d558cu);
                                /* 8c0381e2  mov.l @(8,r5),r2 */
                                r2 = rd32(0x8c0d5590u);
                                /* 8c0381e4  mov.l r3,@(16,r5) */
                                wr32(0x8c0d5598u, r3);
                                /* 8c0381e6  mov.l r2,@(20,r5) */
                                wr32(0x8c0d559cu, r2);
                                /* 8c0381e8  mov.l @(12,r5),r3 */
                                /* 8c0381ea  mov.l r3,@(24,r5) */
                                wr32(0x8c0d55a0u, rd32(0x8c0d5594u));
                                /* 8c0381ec  mov r5,r3 */
                                /* 8c0381ee  fmov.s @(r0,r6),fr3 */
                                fr3 = rdf32(r6 + 0x90u);
                                /* 8c0381f0  mov #44,r0 */
                                r0 = 0x2cu;
                                /* 8c0381f2  fmov.s fr3,@(r0,r5) */
                                wrf32(r0 + r5, fr3);
                                /* 8c0381f4  add #116,r0 */
                                /* 8c0381f6  mov.l r5,@r10 */
                                wr32(r10, 0x8c0d5588u);
                                /* 8c0381f8  fmov.s @(r0,r6),fr3 */
                                fr3 = rdf32(r6 + 0xa0u);
                                /* 8c0381fa  fmov.s fr3,@r11 */
                                wrf32(r11, fr3);
                            }
                            /* 8c0381fc  mov.w @(0x8c038266),r0 */
                            /* 8c0381fe  mov.l @(r0,r6),r3 */
                            /* 8c038200  tst r3,r3 */
                            t = rd32(r6 + 0x8cu) == 0;
                            /* 8c038202  bf/s 0x8c038208; 8c038204  mov r9,r5 */
                            r5 = r9;
                            if (t) {
                                /* 8c038206  mov #1,r5 */
                                r5 = 0x1u;
                            }
                            /* 8c038208  mov.l @(0x8c038284),r2 */
                            /* 8c03820a  mov.l @r2,r3 */
                            /* 8c03820c  tst r3,r3 */
                            t = rd32(0x8c0a5ac4u) == 0;
                            /* 8c03820e  bt/s 0x8c038216; 8c038210  mov #2,r4 */
                            r4 = 0x2u;
                            if (t) {
                                /* 8c038216  mov #100,r0 */
                                /* 8c038218  mov.l @(r0,r8),r0 */
                                /* 8c03821a  tst #0x80,r0 */
                                /* 8c03821c  bf 0x8c038228 */
                                /* 8c03821e  mov.l @(0x8c038288),r1 */
                                /* 8c038220  mov.l @r1,r3 */
                                /* 8c038222  tst r3,r3 */
                                /* 8c038224  bf 0x8c038228 */
                                if ((rd32(r8 + 0x64u) & 0x80u) == 0 && rd32(0x8c0a5b6cu) == 0) {
                                    /* 8c038226  or r4,r5 */
                                    r5 |= r4;
                                }
                            } else {
                                /* 8c038212  bra 0x8c038228; 8c038214  or r4,r5 */
                                r5 |= r4;
                            }
                            /* 8c038228  mov.l @(0x8c038274),r3 */
                            /* 8c03822a  jsr @r3; 8c03822c  mov r12,r4 */
                            r4 = r12;
                            sh4_set_r(13, r13);
                            a.r[0] = r12;
                            a.r[1] = r5;
                            r0 = tc_call(0x8c05d42cu, &a);
                            r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                        } else {
                            /* 8c038186  mov.l @(0x8c03826c),r2 */
                            /* 8c038188  jsr @r2; 8c03818a  mov #0,r4 */
                            r4 = 0x0u;
                            a.r[0] = 0x0u;
                            a.r[1] = 0;
                            r0 = tc_call(0x8c053f54u, &a);
                            /* 8c03818c  mov.l @(0x8c038270),r3 */
                            /* 8c03818e  jsr @r3; 8c038190  nop */
                            a.r[0] = 0;
                            a.r[1] = 0;
                            r0 = tc_call(0x8c025ca0u, &a);
                            r12 = sh4_r(12);
                            /* 8c038192  mov.l @(0x8c038274),r2 */
                            /* 8c038194  mov #2,r5 */
                            /* 8c038196  jsr @r2; 8c038198  mov r12,r4 */
                            r4 = r12;
                            a.r[0] = r12;
                            a.r[1] = 0x2u;
                            r0 = tc_call(0x8c05d42cu, &a);
                            r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                            /* 8c03819a  bra 0x8c03822e; 8c03819c  nop */
                        }
                    } else {
                        /* 8c038104  bra 0x8c03822e; 8c038106  nop */
                    }
                } else {
                    /* 8c0380f4  bra 0x8c03822e; 8c0380f6  nop */
                }
            } else {
                /* 8c03809e  bra 0x8c03822e; 8c0380a0  nop */
            }
        } else {
            /* 8c038092  bra 0x8c03822e; 8c038094  nop */
        }
    } while (0);
    /* 8c03822e  tst r13,r13 */
    /* 8c038230  bt 0x8c038238 */
    if (r13 != 0) {
        /* 8c038232  fldi0 fr3 */
        fr3 = 0.0f;
        /* 8c038234  mov.l r9,@r10 */
        wr32(r10, r9);
        /* 8c038236  fmov.s fr3,@r11 */
        wrf32(r11, fr3);
    }
    /* 8c038238  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c03823a  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c03823c  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c03823e  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c038240  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c038242  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c038244  rts; 8c038246  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
