#include "tc_rt.h"

void fn_8c02c1e0(void)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0, arg_s0 = 0, arg_s1 = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)arg_s0; (void)arg_s1; (void)fr0; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c02c1e0  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c02c1e2  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c02c1e4  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c02c1e6  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c02c1e8  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c02c1ea  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c02c1ec  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c02c1ee  add #-16,r15 */
    r15 -= 16u;
    /* 8c02c1f0  mov #0,r3 */
    r3 = 0x0u;
    /* 8c02c1f2  bsr 0x8c02bbc2; 8c02c1f4  mov.l r3,@(12,r15) */
    wr32(r15 + 12u, r3);
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.fr[4] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    r0 = tc_call(0x8c02bbc2u, &a);
    /* 8c02c1f6  mov.l @(0x8c02c310),r3 */
    /* 8c02c1f8  mov.l @(0x8c02c30c),r1 */
    r1 = 0x7fffffffu;
    /* 8c02c1fa  jsr @r3; 8c02c1fc  mov.l r1,@(4,r15) */
    wr32(r15 + 4u, r1);
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.fr[4] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    r0 = tc_call(0x8c02855eu, &a);
    /* 8c02c1fe  mova @(0x8c02c314),r0 */
    /* 8c02c200  mov.l @(0x8c02c2e8),r3 */
    /* 8c02c202  fmov.s @r0,fr8 */
    fr8 = rdf32(0x8c02c314u);
    /* 8c02c204  mova @(0x8c02c318),r0 */
    /* 8c02c206  fmov.s @r0,fr7 */
    fr7 = rdf32(0x8c02c318u);
    /* 8c02c208  mova @(0x8c02c324),r0 */
    /* 8c02c20a  fmov.s @r0,fr6 */
    fr6 = rdf32(0x8c02c324u);
    /* 8c02c20c  mova @(0x8c02c320),r0 */
    /* 8c02c20e  fmov.s @r0,fr5 */
    fr5 = rdf32(0x8c02c320u);
    /* 8c02c210  mov.l @(4,r15),r4 */
    r4 = rd32(r15 + 4u);
    /* 8c02c212  jsr @r3; 8c02c214  fmov fr5,fr4 */
    fr4 = fr5;
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    a.s[0] = 0;
    a.s[1] = 0;
    r0 = tc_call(0x8c0511a2u, &a);
    /* 8c02c216  mov.l @(0x8c02c300),r3 */
    /* 8c02c218  mov #0,r2 */
    /* 8c02c21a  mov.l r2,@(8,r15) */
    wr32(r15 + 8u, 0x0u);
    /* 8c02c21c  mov #7,r2 */
    /* 8c02c21e  mov.l @r3,r4 */
    r4 = rd32(0x8c0a729cu);
    /* 8c02c220  cmp/ge r2,r4 */
    t = (s32)r4 >= (s32)0x7u;
    /* 8c02c222  bf/s 0x8c02c22a; 8c02c224  mov #0,r11 */
    r11 = 0x0u;
    if (t) {
        /* 8c02c226  add #-6,r4 */
        r4 -= 6u;
        /* 8c02c228  mov.l r4,@(8,r15) */
        wr32(r15 + 8u, r4);
    }
    /* 8c02c22a  mov.l @(0x8c02c32c),r2 */
    /* 8c02c22c  mov #6,r9 */
    r9 = 0x6u;
    /* 8c02c22e  mov.l @(0x8c02c328),r3 */
    /* 8c02c230  mov.l @(0x8c02c304),r13 */
    r13 = 0x8c0d3f60u;
    /* 8c02c232  mov.l @(0x8c02c2ec),r8 */
    r8 = 0xff11429eu;
    /* 8c02c234  mov.l r3,@r15 */
    wr32(r15, 0x8c0d3ce0u);
    /* 8c02c236  mov.l @r2,r4 */
    r4 = rd32(0x8c0a72a0u);
    /* 8c02c238  cmp/gt r9,r4 */
    t = (s32)r4 > (s32)0x6u;
    /* 8c02c23a  bf/s 0x8c02c242; 8c02c23c  mov #1,r12 */
    r12 = 0x1u;
    if (!t) {
        /* 8c02c242  mov r4,r1 */
        r1 = r4;
    } else {
        /* 8c02c23e  bra 0x8c02c244; 8c02c240  mov r9,r1 */
        r1 = r9;
    }
    /* 8c02c244  cmp/pz r1 */
    /* 8c02c246  bt 0x8c02c24c */
    if ((s32)r1 >= 0) {
        for (;;) {
            /* 8c02c24c  mov #0,r3 */
            /* 8c02c24e  mov.l r3,@(4,r15) */
            wr32(r15 + 4u, 0x0u);
            /* 8c02c250  mov.l @(8,r15),r4 */
            r4 = rd32(r15 + 8u);
            /* 8c02c252  mov.l @r15,r5 */
            r5 = rd32(r15);
            /* 8c02c254  add r11,r4 */
            r4 += r11;
            /* 8c02c256  mov.l @(0x8c02c330),r3 */
            /* 8c02c258  shll2 r4 */
            r4 <<= 2;
            /* 8c02c25a  mov.l @r5,r5 */
            r5 = rd32(r5);
            /* 8c02c25c  shll2 r4 */
            r4 <<= 2;
            /* 8c02c25e  jsr @r3; 8c02c260  add r13,r4 */
            r4 += r13;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.s[0] = 0;
            a.s[1] = 0;
            r0 = tc_call(0x8c067ed8u, &a);
            r8 = sh4_r(8); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c02c262  tst r0,r0 */
            /* 8c02c264  bt 0x8c02c26a */
            if (r0 != 0) {
                /* 8c02c266  mov #9,r3 */
                /* 8c02c268  mov.l r3,@(4,r15) */
                wr32(r15 + 4u, 0x9u);
            }
            /* 8c02c26a  lds r11,fpul */
            fpul = r11;
            /* 8c02c26c  mova @(0x8c02c334),r0 */
            /* 8c02c26e  mov.l @(0x8c02c300),r2 */
            /* 8c02c270  fmov.s @r0,fr6 */
            fr6 = rdf32(0x8c02c334u);
            /* 8c02c272  mova @(0x8c02c338),r0 */
            /* 8c02c274  float fpul,fr3 */
            fr3 = (f32)(s32)fpul;
            /* 8c02c276  mov.l @(8,r15),r10 */
            r10 = rd32(r15 + 8u);
            /* 8c02c278  mov.l @r2,r3 */
            r3 = rd32(0x8c0a729cu);
            /* 8c02c27a  add r11,r10 */
            r10 += r11;
            /* 8c02c27c  fmov.s @r0,fr0 */
            fr0 = rdf32(0x8c02c338u);
            /* 8c02c27e  cmp/eq r3,r10 */
            t = r10 == r3;
            /* 8c02c280  bf/s 0x8c02c348; 8c02c282  fmac fr0,fr3,fr6 */
            fr6 = sh4_fmac(fr0, fr3, fr6);
            if (!t) {
                /* 8c02c348  mov r10,r4 */
                /* 8c02c34a  mov.l r12,@-r15 */
                r15 -= 4u;
                wr32(r15, r12);
                /* 8c02c34c  shll2 r4 */
                r4 = r10 << 2;
                /* 8c02c34e  mov.l r8,@-r15 */
                r15 -= 4u;
                wr32(r15, r8);
                /* 8c02c350  shll2 r4 */
                r4 <<= 2;
                /* 8c02c352  mov.l @(12,r15),r3 */
                r3 = rd32(r15 + 12u);
                /* 8c02c354  mova @(0x8c02c460),r0 */
                /* 8c02c356  mov.w @(0x8c02c450),r7 */
                /* 8c02c358  add r13,r4 */
                r4 += r13;
                /* 8c02c35a  fmov.s @r0,fr7 */
                fr7 = rdf32(0x8c02c460u);
                /* 8c02c35c  add r3,r4 */
                r4 += r3;
                /* 8c02c35e  mov.l @(0x8c02c468),r3 */
                /* 8c02c360  mova @(0x8c02c464),r0 */
                /* 8c02c362  fmov.s @r0,fr5 */
                fr5 = rdf32(0x8c02c464u);
                /* 8c02c364  mov #0,r5 */
                /* 8c02c366  mov #1,r6 */
                /* 8c02c368  jsr @r3; 8c02c36a  fldi1 fr4 */
                fr4 = 1.0f;
                sh4_set_r(10, r10);
                arg_s0 = rd32(r15);
                arg_s1 = rd32(r15 + 4u);
                a.r[0] = r4;
                a.r[1] = 0x0u;
                a.r[2] = 0x1u;
                a.r[3] = 0xffffe700u;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.fr[4] = 0;
                a.s[0] = arg_s0;
                a.s[1] = arg_s1;
                r0 = tc_call(0x8c02872cu, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c02c36c  add #8,r15 */
                r15 += 8u;
            } else {
                /* 8c02c284  mov r10,r4 */
                /* 8c02c286  mov.l r12,@-r15 */
                r15 -= 4u;
                wr32(r15, r12);
                /* 8c02c288  shll2 r4 */
                r4 = r10 << 2;
                /* 8c02c28a  mov.l r8,@-r15 */
                r15 -= 4u;
                wr32(r15, r8);
                /* 8c02c28c  shll2 r4 */
                r4 <<= 2;
                /* 8c02c28e  mov.l @(12,r15),r3 */
                r3 = rd32(r15 + 12u);
                /* 8c02c290  mova @(0x8c02c2f4),r0 */
                /* 8c02c292  mov.l @(0x8c02c2f0),r7 */
                /* 8c02c294  add r13,r4 */
                r4 += r13;
                /* 8c02c296  fmov.s @r0,fr7 */
                fr7 = rdf32(0x8c02c2f4u);
                /* 8c02c298  add r3,r4 */
                r4 += r3;
                /* 8c02c29a  mov.l @(0x8c02c308),r3 */
                /* 8c02c29c  mova @(0x8c02c2fc),r0 */
                /* 8c02c29e  fmov.s @r0,fr5 */
                fr5 = rdf32(0x8c02c2fcu);
                /* 8c02c2a0  mov #0,r5 */
                /* 8c02c2a2  mov #1,r6 */
                /* 8c02c2a4  jsr @r3; 8c02c2a6  fldi1 fr4 */
                fr4 = 1.0f;
                sh4_set_r(10, r10);
                arg_s0 = rd32(r15);
                arg_s1 = rd32(r15 + 4u);
                a.r[0] = r4;
                a.r[1] = 0x0u;
                a.r[2] = 0x1u;
                a.r[3] = 0xffff6600u;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.fr[4] = 0;
                a.s[0] = arg_s0;
                a.s[1] = arg_s1;
                r0 = tc_call(0x8c02872cu, &a);
                r10 = sh4_r(10); r13 = sh4_r(13);
                /* 8c02c2a8  add #8,r15 */
                r15 += 8u;
                /* 8c02c2aa  mov.l @r15,r5 */
                r5 = rd32(r15);
                /* 8c02c2ac  mov r10,r4 */
                /* 8c02c2ae  mov.l @(0x8c02c330),r3 */
                /* 8c02c2b0  shll2 r4 */
                r4 = r10 << 2;
                /* 8c02c2b2  mov.l @r5,r5 */
                r5 = rd32(r5);
                /* 8c02c2b4  shll2 r4 */
                r4 <<= 2;
                /* 8c02c2b6  jsr @r3; 8c02c2b8  add r13,r4 */
                r4 += r13;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.fr[4] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                r0 = tc_call(0x8c067ed8u, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c02c2ba  tst r0,r0 */
                /* 8c02c2bc  bt 0x8c02c2e0 */
                if (r0 == 0) {
                    /* 8c02c2e0  bra 0x8c02c36e; 8c02c2e2  mov.l r12,@(12,r15) */
                    wr32(r15 + 12u, r12);
                } else {
                    /* 8c02c2be  mov.l @(0x8c02c300),r3 */
                    /* 8c02c2c0  mov.l @(0x8c02c33c),r4 */
                    /* 8c02c2c2  mov.l @r3,r5 */
                    /* 8c02c2c4  mov.l @(0x8c02c330),r2 */
                    /* 8c02c2c6  shll2 r5 */
                    /* 8c02c2c8  shll2 r5 */
                    /* 8c02c2ca  add r13,r5 */
                    r5 = (rd32(0x8c0a729cu) << 4) + r13;
                    /* 8c02c2cc  jsr @r2; 8c02c2ce  add #9,r5 */
                    r5 += 9u;
                    a.r[0] = 0x8c0a72a4u;
                    a.r[1] = r5;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    a.fr[4] = 0;
                    a.s[0] = 0;
                    a.s[1] = 0;
                    r0 = tc_call(0x8c067ed8u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c02c2d0  tst r0,r0 */
                    /* 8c02c2d2  bf 0x8c02c36e */
                    /* 8c02c2d4  mov.l @(0x8c02c344),r0 */
                    /* 8c02c2d6  mov.l @(0x8c02c340),r1 */
                    /* 8c02c2d8  mov.l @r0,r3 */
                    /* 8c02c2da  mov.l @r1,r2 */
                    /* 8c02c2dc  cmp/eq r2,r3 */
                    /* 8c02c2de  bf 0x8c02c36e */
                    if (r0 == 0 && rd32(0x8c0a7298u) == rd32(0x8c0a72a8u)) {
                        /* 8c02c2e0  bra 0x8c02c36e; 8c02c2e2  mov.l r12,@(12,r15) */
                        wr32(r15 + 12u, r12);
                    }
                }
            }
            /* 8c02c36e  mov.l @(0x8c02c46c),r2 */
            r2 = 0x8c0a72a0u;
            /* 8c02c370  mov.l @r2,r3 */
            /* 8c02c372  cmp/gt r9,r3 */
            t = (s32)rd32(0x8c0a72a0u) > (s32)r9;
            /* 8c02c374  bf/s 0x8c02c37c; 8c02c376  add #1,r11 */
            r11 += 1u;
            if (!t) {
                /* 8c02c37c  mov.l @r2,r2 */
                r2 = rd32(r2);
            } else {
                /* 8c02c378  bra 0x8c02c37e; 8c02c37a  mov r9,r2 */
                r2 = r9;
            }
            /* 8c02c37e  cmp/gt r2,r11 */
            /* 8c02c380  bt 0x8c02c386 */
            if ((s32)r11 > (s32)r2) break;
            /* 8c02c382  bra 0x8c02c24c; 8c02c384  nop */
        }
    } else {
        /* 8c02c248  bra 0x8c02c386; 8c02c24a  nop */
    }
    /* 8c02c386  mov.l @(0x8c02c46c),r2 */
    /* 8c02c388  mov.l @r2,r3 */
    /* 8c02c38a  cmp/pl r3 */
    /* 8c02c38c  bf 0x8c02c3ce */
    if ((s32)rd32(0x8c0a72a0u) > 0) {
        /* 8c02c38e  mova @(0x8c02c460),r0 */
        /* 8c02c390  mov.l @(0x8c02c470),r13 */
        r13 = 0x8c0cd33cu;
        /* 8c02c392  fmov.s @r0,fr8 */
        fr8 = rdf32(0x8c02c460u);
        /* 8c02c394  mova @(0x8c02c474),r0 */
        /* 8c02c396  fmov.s @r0,fr7 */
        fr7 = rdf32(0x8c02c474u);
        /* 8c02c398  mova @(0x8c02c478),r0 */
        /* 8c02c39a  fmov.s @r0,fr6 */
        fr6 = rdf32(0x8c02c478u);
        /* 8c02c39c  mova @(0x8c02c47c),r0 */
        /* 8c02c39e  mov.l @(16,r13),r5 */
        r5 = rd32(0x8c0cd34cu);
        /* 8c02c3a0  mov #-1,r6 */
        /* 8c02c3a2  mov.l @(0x8c02c480),r3 */
        /* 8c02c3a4  fmov.s @r0,fr5 */
        fr5 = rdf32(0x8c02c47cu);
        /* 8c02c3a6  mov.w @(0x8c02c452),r7 */
        /* 8c02c3a8  fmov fr7,fr4 */
        fr4 = fr7;
        /* 8c02c3aa  jsr @r3; 8c02c3ac  mov r13,r4 */
        r4 = r13;
        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = 0x8c0cd33cu;
        a.r[1] = r5;
        a.r[2] = 0xffffffffu;
        a.r[3] = 0xffffc001u;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        a.s[0] = 0;
        a.s[1] = 0;
        r0 = tc_call(0x8c029308u, &a);
        r13 = sh4_r(13);
        /* 8c02c3ae  mova @(0x8c02c460),r0 */
        /* 8c02c3b0  mov.l @(16,r13),r5 */
        r5 = rd32(r13 + 16u);
        /* 8c02c3b2  fmov.s @r0,fr8 */
        fr8 = rdf32(0x8c02c460u);
        /* 8c02c3b4  mova @(0x8c02c484),r0 */
        /* 8c02c3b6  fmov.s @r0,fr7 */
        fr7 = rdf32(0x8c02c484u);
        /* 8c02c3b8  mova @(0x8c02c474),r0 */
        /* 8c02c3ba  fmov.s @r0,fr6 */
        fr6 = rdf32(0x8c02c474u);
        /* 8c02c3bc  mova @(0x8c02c488),r0 */
        /* 8c02c3be  fmov.s @r0,fr5 */
        fr5 = rdf32(0x8c02c488u);
        /* 8c02c3c0  mova @(0x8c02c47c),r0 */
        /* 8c02c3c2  mov.l @(0x8c02c480),r3 */
        /* 8c02c3c4  mov #-1,r6 */
        /* 8c02c3c6  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c02c47cu);
        /* 8c02c3c8  mov.w @(0x8c02c454),r7 */
        /* 8c02c3ca  jsr @r3; 8c02c3cc  mov r13,r4 */
        r4 = r13;
        a.r[0] = r13;
        a.r[1] = r5;
        a.r[2] = 0xffffffffu;
        a.r[3] = 0x3fffu;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        a.s[0] = 0;
        a.s[1] = 0;
        r0 = tc_call(0x8c029308u, &a);
        r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    }
    /* 8c02c3ce  mov.l @(12,r15),r2 */
    /* 8c02c3d0  tst r2,r2 */
    /* 8c02c3d2  bf 0x8c02c43e */
    if (rd32(r15 + 12u) == 0) {
        /* 8c02c3d4  mov.w @(0x8c02c456),r3 */
        /* 8c02c3d6  mov #100,r6 */
        /* 8c02c3d8  mov.w @(0x8c02c458),r5 */
        /* 8c02c3da  mov #90,r7 */
        /* 8c02c3dc  mov.l @(0x8c02c48c),r2 */
        /* 8c02c3de  mov.l r3,@-r15 */
        r15 -= 4u;
        wr32(r15, 0xfa0u);
        /* 8c02c3e0  jsr @r2; 8c02c3e2  mov #30,r4 */
        r4 = 0x1eu;
        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        arg_s0 = rd32(r15);
        a.r[0] = 0x1eu;
        a.r[1] = 0x172u;
        a.r[2] = 0x64u;
        a.r[3] = 0x5au;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.s[0] = arg_s0;
        a.s[1] = 0;
        r0 = tc_call(0x8c0299a4u, &a);
        /* 8c02c3e4  mov.l @(0x8c02c494),r3 */
        /* 8c02c3e6  mov.l @(0x8c02c490),r4 */
        /* 8c02c3e8  jsr @r3; 8c02c3ea  fldi0 fr4 */
        fr4 = 0.0f;
        a.r[0] = 0x8c0cefc4u;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        r0 = tc_call(0x8c028528u, &a);
        /* 8c02c3ec  mova @(0x8c02c498),r0 */
        /* 8c02c3ee  mov.l @(0x8c02c490),r4 */
        /* 8c02c3f0  mov.l @(0x8c02c49c),r3 */
        /* 8c02c3f2  mov.w @(0x8c02c45c),r5 */
        r5 = 0x2710u;
        /* 8c02c3f4  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c02c498u);
        /* 8c02c3f6  mov.w @(0x8c02c45a),r6 */
        /* 8c02c3f8  jsr @r3; 8c02c3fa  mov #0,r7 */
        r7 = 0x0u;
        a.r[0] = 0x8c0cefc4u;
        a.r[1] = 0x2710u;
        a.r[2] = 0x7fffu;
        a.r[3] = 0x0u;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        r0 = tc_call(0x8c061180u, &a);
        /* 8c02c3fc  mov.l @(0x8c02c4a8),r3 */
        /* 8c02c3fe  mov.l @(0x8c02c4a4),r4 */
        /* 8c02c400  mov.l @(0x8c02c4a0),r2 */
        r2 = 0x8c0a76c4u;
        /* 8c02c402  jsr @r3; 8c02c404  mov.l @r2,r5 */
        r5 = rd32(r2);
        a.r[0] = 0x8c0cefa0u;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        r0 = tc_call(0x8c05078cu, &a);
        /* 8c02c406  mov.l @(0x8c02c4ac),r2 */
        /* 8c02c408  mov.w @(0x8c02c45e),r4 */
        /* 8c02c40a  jsr @r2; 8c02c40c  nop */
        a.r[0] = 0x5555u;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        r0 = tc_call(0x8c028e94u, &a);
        /* 8c02c40e  mov.l @(0x8c02c4b0),r3 */
        /* 8c02c410  mov.l @(0x8c02c4b4),r2 */
        /* 8c02c412  mov.l @(0x8c02c4a4),r4 */
        /* 8c02c414  mov.l @r3,r5 */
        r5 = rd32(0x8c0cf030u);
        /* 8c02c416  jsr @r2; 8c02c418  add #8,r5 */
        r5 += 8u;
        a.r[0] = 0x8c0cefa0u;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        r0 = tc_call(0x8c028f6au, &a);
        r8 = sh4_r(8); r12 = sh4_r(12);
        /* 8c02c41a  mova @(0x8c02c460),r0 */
        /* 8c02c41c  mov.l @(0x8c02c4c0),r4 */
        /* 8c02c41e  mov #0,r6 */
        /* 8c02c420  mov.l @(0x8c02c468),r3 */
        /* 8c02c422  mov.l r12,@-r15 */
        r15 -= 4u;
        wr32(r15, r12);
        /* 8c02c424  mov r6,r5 */
        /* 8c02c426  mov.w @(0x8c02c450),r7 */
        /* 8c02c428  mov.l r8,@-r15 */
        r15 -= 4u;
        wr32(r15, r8);
        /* 8c02c42a  fmov.s @r0,fr7 */
        fr7 = rdf32(0x8c02c460u);
        /* 8c02c42c  mova @(0x8c02c4b8),r0 */
        /* 8c02c42e  fmov.s @r0,fr6 */
        fr6 = rdf32(0x8c02c4b8u);
        /* 8c02c430  mova @(0x8c02c4bc),r0 */
        /* 8c02c432  fmov.s @r0,fr5 */
        fr5 = rdf32(0x8c02c4bcu);
        /* 8c02c434  mova @(0x8c02c4c4),r0 */
        r0 = 0x8c02c4c4u;
        /* 8c02c436  mov.l @r4,r4 */
        r4 = rd32(0x8c0d3cdcu);
        /* 8c02c438  jsr @r3; 8c02c43a  fmov.s @r0,fr4 */
        fr4 = rdf32(r0);
        arg_s0 = rd32(r15);
        arg_s1 = rd32(r15 + 4u);
        a.r[0] = r4;
        a.r[1] = 0x0u;
        a.r[2] = 0x0u;
        a.r[3] = 0xffffe700u;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = 0;
        a.s[0] = arg_s0;
        a.s[1] = arg_s1;
        r0 = tc_call(0x8c02872cu, &a);
        r13 = sh4_r(13);
        /* 8c02c43c  add #12,r15 */
        r15 += 12u;
    }
    /* 8c02c43e  add #16,r15 */
    r15 += 16u;
    /* 8c02c440  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c02c442  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c02c444  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c02c446  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c02c448  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c02c44a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c02c44c  rts; 8c02c44e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
