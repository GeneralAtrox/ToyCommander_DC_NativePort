#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c03a134(s32 param_2)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = sh4_r(5);
    r6 = sh4_r(6);
    r7 = sh4_r(7);
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c03a134  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c03a136  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c03a138  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c03a13a  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c03a13c  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c03a13e  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c03a140  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c03a142  add #-20,r15 */
    r15 -= 20u;
    /* 8c03a144  mov.w @(0x8c03a25e),r0 */
    /* 8c03a146  mov r4,r8 */
    r8 = r4;
    /* 8c03a148  mov.l @(r0,r8),r10 */
    r10 = rd32(r4 + 0x10cu);
    /* 8c03a14a  mov.w @(0x8c03a260),r0 */
    /* 8c03a14c  mov.l @(r0,r10),r11 */
    r11 = rd32(r10 + 0x20cu);
    /* 8c03a14e  tst r11,r11 */
    /* 8c03a150  bf 0x8c03a156 */
    if (r11 != 0) {
        /* 8c03a156  mov.l @(8,r11),r2 */
        /* 8c03a158  tst r2,r2 */
        /* 8c03a15a  bf 0x8c03a160 */
        if (rd32(r11 + 8u) != 0) {
            /* 8c03a160  mov.w @(0x8c03a262),r0 */
            /* 8c03a162  mov.w @(0x8c03a266),r4 */
            r4 = 0xa8u;
            /* 8c03a164  mov.l @(r0,r10),r3 */
            /* 8c03a166  mov.w @(0x8c03a264),r0 */
            /* 8c03a168  mov.l r3,@r15 */
            wr32(r15, rd32(r10 + 0x210u));
            /* 8c03a16a  mov.l @(r0,r8),r12 */
            r12 = rd32(r8 + 0x108u);
            /* 8c03a16c  mov #32,r0 */
            /* 8c03a16e  mov.l @(0x8c03a270),r3 */
            /* 8c03a170  mov r12,r13 */
            r13 = r12;
            /* 8c03a172  fmov.s @(r0,r13),fr6 */
            fr6 = rdf32(r12 + 0x20u);
            /* 8c03a174  mov #20,r0 */
            /* 8c03a176  fmov.s @(r0,r13),fr5 */
            fr5 = rdf32(r12 + 0x14u);
            /* 8c03a178  mov #8,r0 */
            /* 8c03a17a  fmov.s @(r0,r13),fr4 */
            fr4 = rdf32(r12 + 0x8u);
            /* 8c03a17c  jsr @r3; 8c03a17e  add r12,r4 */
            r4 += r12;
            sh4_set_r(4, r4); sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c061394u, &a);
            fr0 = u2f(r0);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r8 = sh4_r(8); r11 = sh4_r(11);
            /* 8c03a180  mova @(0x8c03a274),r0 */
            /* 8c03a182  fldi0 fr2 */
            fr2 = 0.0f;
            /* 8c03a184  fmov.s @r0,fr3 */
            fr3 = rdf32(0x8c03a274u);
            /* 8c03a186  mov #4,r0 */
            r0 = 0x4u;
            /* 8c03a188  mov.w @(0x8c03a268),r9 */
            r9 = 0x4000u;
            /* 8c03a18a  fmul fr3,fr0 */
            fr0 = fr0 * fr3;
            /* 8c03a18c  fcmp/gt fr0,fr2 */
            t = fr2 > fr0;
            /* 8c03a18e  bf/s 0x8c03a19e; 8c03a190  fmov.s fr0,@(r0,r15) */
            wrf32(r0 + r15, fr0);
            if (t) {
                /* 8c03a192  mov #4,r0 */
                /* 8c03a194  mov.w @(0x8c03a26a),r9 */
                r9 = 0xffffc000u;
                /* 8c03a196  fmov.s @(r0,r15),fr2 */
                fr2 = rdf32(r15 + 0x4u);
                /* 8c03a198  mov #4,r0 */
                r0 = 0x4u;
                /* 8c03a19a  fneg fr2 */
                fr2 = -fr2;
                /* 8c03a19c  fmov.s fr2,@(r0,r15) */
                wrf32(r0 + r15, fr2);
            }
            /* 8c03a19e  mov.l @r15,r13 */
            /* 8c03a1a0  mov.l @(0x8c03a278),r3 */
            /* 8c03a1a2  mov.l @(4,r13),r13 */
            r13 = rd32(rd32(r15) + 4u);
            /* 8c03a1a4  mov.l @(12,r11),r12 */
            r12 = rd32(r11 + 12u);
            /* 8c03a1a6  jsr @r3; 8c03a1a8  mov r8,r4 */
            r4 = r8;
            sh4_set_r(4, r4); sh4_set_r(9, r9); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r8;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c0104feu, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c03a1aa  mov.l r0,@(12,r15) */
            wr32(r15 + 12u, r0);
            /* 8c03a1ac  mov #1,r2 */
            /* 8c03a1ae  mov.w @(0x8c03a26c),r0 */
            /* 8c03a1b0  mov.l @(0x8c03a27c),r8 */
            r8 = 0x8c0a76c4u;
            /* 8c03a1b2  mov.l @(r0,r10),r3 */
            /* 8c03a1b4  mov.l r3,@(16,r15) */
            wr32(r15 + 16u, rd32(r10 + 0x214u));
            /* 8c03a1b6  mov.l r2,@(8,r15) */
            wr32(r15 + 8u, 0x1u);
            /* 8c03a1b8  mov.l @(8,r11),r3 */
            r3 = rd32(r11 + 8u);
            /* 8c03a1ba  mov.w @(0x8c03a26e),r11 */
            r11 = 0x1388u;
            /* 8c03a1bc  cmp/pl r3 */
            t = (s32)r3 > 0;
            /* 8c03a1be  mov.l r3,@r15 */
            wr32(r15, r3);
            /* 8c03a1c0  bt/s 0x8c03a1c8; 8c03a1c2  mov #0,r10 */
            r10 = 0x0u;
            if (t) {
                for (;;) {
                    /* 8c03a1c8  mov.l @r12,r0 */
                    /* 8c03a1ca  cmp/eq #-1,r0 */
                    /* 8c03a1cc  bf 0x8c03a1d2 */
                    if (rd32(r12) != 0xffffffffu) {
                        /* 8c03a1d2  mov #4,r0 */
                        /* 8c03a1d4  fldi0 fr3 */
                        /* 8c03a1d6  fmov.s @(r0,r12),fr2 */
                        /* 8c03a1d8  fcmp/gt fr3,fr2 */
                        /* 8c03a1da  bf 0x8c03a2cc */
                        if (rdf32(r12 + 0x4u) > (0.0f)) {
                            /* 8c03a1dc  mov.l @r12,r3 */
                            r3 = rd32(r12);
                            /* 8c03a1de  mov.l @(12,r15),r2 */
                            r2 = rd32(r15 + 12u);
                            /* 8c03a1e0  mov r3,r1 */
                            r1 = r3;
                            /* 8c03a1e2  shll r3 */
                            r3 <<= 1;
                            /* 8c03a1e4  add r1,r3 */
                            r3 += r1;
                            /* 8c03a1e6  shll2 r3 */
                            r3 <<= 2;
                            /* 8c03a1e8  add #24,r2 */
                            r2 += 24u;
                            /* 8c03a1ea  shll r3 */
                            r3 <<= 1;
                            /* 8c03a1ec  add r2,r3 */
                            r3 += r2;
                            /* 8c03a1ee  mov #12,r2 */
                            /* 8c03a1f0  add r3,r2 */
                            r2 = 0xcu + r3;
                            /* 8c03a1f2  mov.l @(0x8c03a280),r3 */
                            /* 8c03a1f4  mov.l r2,@-r15 */
                            r15 -= 4u;
                            wr32(r15, r2);
                            /* 8c03a1f6  jsr @r3; 8c03a1f8  mov r13,r4 */
                            r4 = r13;
                            sh4_set_r(4, r4); sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                            a.r[0] = r13;
                            a.r[1] = r5;
                            a.r[2] = r6;
                            a.r[3] = r7;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.fr[2] = 0;
                            a.rlo[0] = 0;
                            a.rlo[1] = 0;
                            r0 = tc_call(0x8c014aecu, &a);
                            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            /* 8c03a1fa  mov.l @r15+,r1 */
                            r1 = rd32(r15);
                            r15 += 4u;
                            /* 8c03a1fc  mov.w r0,@r1 */
                            wr16(r1, (u16)r0);
                            /* 8c03a1fe  mov.l @(16,r15),r2 */
                            /* 8c03a200  mov.l @(8,r15),r3 */
                            /* 8c03a202  tst r3,r2 */
                            /* 8c03a204  bt 0x8c03a228 */
                            if ((rd32(r15 + 16u) & rd32(r15 + 8u)) == 0) {
                                /* 8c03a228  mov.l @(20,r13),r2 */
                                /* 8c03a22a  tst r2,r2 */
                                /* 8c03a22c  bf 0x8c03a24e */
                                if (rd32(r13 + 20u) == 0) {
                                    /* 8c03a22e  mova @(0x8c03a284),r0 */
                                    /* 8c03a230  mov.l @r8,r3 */
                                    r3 = rd32(r8);
                                    /* 8c03a232  fmov.s @r0,fr3 */
                                    /* 8c03a234  mov #4,r0 */
                                    /* 8c03a236  fmov.s @(r0,r12),fr2 */
                                    /* 8c03a238  mov #4,r0 */
                                    /* 8c03a23a  fmov.s @(r0,r15),fr1 */
                                    /* 8c03a23c  mova @(0x8c03a288),r0 */
                                    /* 8c03a23e  fmul fr3,fr2 */
                                    /* 8c03a240  fdiv fr2,fr1 */
                                    fr1 = rdf32(r15 + 0x4u) / (rdf32(r12 + 0x4u) * rdf32(0x8c03a284u));
                                    /* 8c03a242  fmov.s @r0,fr2 */
                                    fr2 = rdf32(0x8c03a288u);
                                    /* 8c03a244  mov.l r3,@(20,r13) */
                                    wr32(r13 + 20u, r3);
                                    /* 8c03a246  fmul fr2,fr1 */
                                    /* 8c03a248  ftrc fr1,fpul */
                                    fpul = (u32)sh4_ftrc((fr1 * fr2));
                                    /* 8c03a24a  sts fpul,r4 */
                                    /* 8c03a24c  mov.l r4,@(24,r13) */
                                    wr32(r13 + 24u, fpul);
                                }
                                /* 8c03a24e  mov.l @(20,r13),r2 */
                                r2 = rd32(r13 + 20u);
                                /* 8c03a250  mov.l @r8,r4 */
                                r4 = rd32(r8);
                                /* 8c03a252  add r11,r2 */
                                r2 += r11;
                                /* 8c03a254  cmp/hi r2,r4 */
                                /* 8c03a256  bf 0x8c03a28c */
                                if (r4 <= r2) {
                                    /* 8c03a28c  mov.l @(20,r13),r3 */
                                    r3 = rd32(r13 + 20u);
                                    /* 8c03a28e  sub r3,r4 */
                                    r4 -= r3;
                                    /* 8c03a290  mov r4,r1 */
                                    /* 8c03a292  mov r11,r0 */
                                    r0 = r11;
                                    /* 8c03a294  nop */
                                    /* 8c03a296  mov.l @(0x8c03a3a4),r2 */
                                    /* 8c03a298  jsr @r2; 8c03a29a  nop */
                                    sh4_set_r(4, r4);
                                    a.r[0] = r4;
                                    a.r[1] = r5;
                                    a.r[2] = r6;
                                    a.r[3] = r7;
                                    a.fr[0] = 0;
                                    a.fr[1] = 0;
                                    a.fr[2] = 0;
                                    a.rlo[0] = r0;
                                    a.rlo[1] = r4;
                                    r0 = tc_call(0x8c067d18u, &a);
                                    r4 = sh4_r(4); r7 = sh4_r(7); r9 = sh4_r(9); r13 = sh4_r(13);
                                    /* 8c03a29c  lds r0,fpul */
                                    fpul = r0;
                                    /* 8c03a29e  cmp/pz r0 */
                                    t = (s32)r0 >= 0;
                                    /* 8c03a2a0  bt/s 0x8c03a2ac; 8c03a2a2  float fpul,fr3 */
                                    fr3 = (f32)(s32)fpul;
                                    if (!t) {
                                        /* 8c03a2a4  mov.l @(0x8c03a3a8),r3 */
                                        /* 8c03a2a6  lds r3,fpul */
                                        /* 8c03a2a8  fsts fpul,fr2 */
                                        /* 8c03a2aa  fadd fr2,fr3 */
                                        fr3 = fr3 + u2f(0x4f800000u);
                                    }
                                    /* 8c03a2ac  mov.l @(24,r13),r3 */
                                    r3 = rd32(r13 + 24u);
                                    /* 8c03a2ae  fneg fr3 */
                                    fr3 = -fr3;
                                    /* 8c03a2b0  lds r3,fpul */
                                    fpul = r3;
                                    /* 8c03a2b2  fmov fr3,fr4 */
                                    /* 8c03a2b4  fldi1 fr2 */
                                    /* 8c03a2b6  fadd fr2,fr4 */
                                    fr4 = fr3 + (1.0f);
                                    /* 8c03a2b8  float fpul,fr3 */
                                    fr3 = (f32)(s32)fpul;
                                    /* 8c03a2ba  mov.l @(12,r13),r6 */
                                    /* 8c03a2bc  add r9,r6 */
                                    r6 = rd32(r13 + 12u) + r9;
                                    /* 8c03a2be  fmov fr3,fr1 */
                                    /* 8c03a2c0  fmul fr4,fr1 */
                                    /* 8c03a2c2  ftrc fr1,fpul */
                                    fpul = (u32)sh4_ftrc((fr3 * fr4));
                                    /* 8c03a2c4  sts fpul,r5 */
                                    r5 = fpul;
                                } else {
                                    /* 8c03a258  mov.l @(12,r13),r6 */
                                    r6 = rd32(r13 + 12u);
                                    /* 8c03a25a  bra 0x8c03a2c6; 8c03a25c  mov r10,r5 */
                                    r5 = r10;
                                }
                            } else {
                                /* 8c03a206  mova @(0x8c03a284),r0 */
                                /* 8c03a208  mov.l r10,@(20,r13) */
                                wr32(r13 + 20u, r10);
                                /* 8c03a20a  fmov.s @r0,fr3 */
                                fr3 = rdf32(0x8c03a284u);
                                /* 8c03a20c  mov #4,r0 */
                                /* 8c03a20e  fmov.s @(r0,r12),fr2 */
                                fr2 = rdf32(r12 + 0x4u);
                                /* 8c03a210  mov #4,r0 */
                                /* 8c03a212  fmov.s @(r0,r15),fr1 */
                                fr1 = rdf32(r15 + 0x4u);
                                /* 8c03a214  mova @(0x8c03a288),r0 */
                                /* 8c03a216  fmul fr3,fr2 */
                                fr2 = fr2 * fr3;
                                /* 8c03a218  mov.l @(12,r13),r6 */
                                /* 8c03a21a  add r9,r6 */
                                r6 = rd32(r13 + 12u) + r9;
                                /* 8c03a21c  fdiv fr2,fr1 */
                                /* 8c03a21e  fmov.s @r0,fr2 */
                                /* 8c03a220  fmul fr2,fr1 */
                                /* 8c03a222  ftrc fr1,fpul */
                                fpul = (u32)sh4_ftrc(((fr1 / fr2) * rdf32(0x8c03a288u)));
                                /* 8c03a224  bra 0x8c03a2c6; 8c03a226  sts fpul,r5 */
                                r5 = fpul;
                            }
                            /* 8c03a2c6  mov.l @(0x8c03a3ac),r3 */
                            /* 8c03a2c8  jsr @r3; 8c03a2ca  mov r13,r4 */
                            r4 = r13;
                            sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6);
                            a.r[0] = r13;
                            a.r[1] = r5;
                            a.r[2] = r6;
                            a.r[3] = r7;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.fr[2] = 0;
                            a.rlo[0] = 0;
                            a.rlo[1] = 0;
                            r0 = tc_call(0x8c014a74u, &a);
                            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r8 = sh4_r(8); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        }
                    } else {
                        /* 8c03a1ce  bra 0x8c03a2cc; 8c03a1d0  nop */
                    }
                    /* 8c03a2cc  mov.l @(8,r15),r2 */
                    r2 = rd32(r15 + 8u);
                    /* 8c03a2ce  add #12,r12 */
                    r12 += 12u;
                    /* 8c03a2d0  shll r2 */
                    r2 <<= 1;
                    /* 8c03a2d2  mov.l r2,@(8,r15) */
                    wr32(r15 + 8u, r2);
                    /* 8c03a2d4  mov.l @r15,r3 */
                    /* 8c03a2d6  add #-1,r3 */
                    r3 = rd32(r15) - 1u;
                    /* 8c03a2d8  cmp/pl r3 */
                    t = (s32)r3 > 0;
                    /* 8c03a2da  mov.l r3,@r15 */
                    wr32(r15, r3);
                    /* 8c03a2dc  bf/s 0x8c03a2e4; 8c03a2de  add #28,r13 */
                    r13 += 28u;
                    if (!t) break;
                    /* 8c03a2e0  bra 0x8c03a1c8; 8c03a2e2  nop */
                }
            } else {
                /* 8c03a1c4  bra 0x8c03a2e4; 8c03a1c6  nop */
            }
        } else {
            /* 8c03a15c  bra 0x8c03a2e4; 8c03a15e  nop */
        }
    } else {
        /* 8c03a152  bra 0x8c03a2e4; 8c03a154  nop */
    }
    /* 8c03a2e4  add #20,r15 */
    r15 += 20u;
    /* 8c03a2e6  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c03a2e8  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c03a2ea  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c03a2ec  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c03a2ee  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c03a2f0  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c03a2f2  rts; 8c03a2f4  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
