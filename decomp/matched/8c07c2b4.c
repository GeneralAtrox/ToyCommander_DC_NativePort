#include "tc_rt.h"

u32 fn_8c07c2b4(s32 param_r4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c07c2b4  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c07c2b6  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c07c2b8  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c07c2ba  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c07c2bc  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c07c2be  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c07c2c0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c07c2c2  add #-16,r15 */
    r15 -= 16u;
    /* 8c07c2c4  mov r4,r3 */
    /* 8c07c2c6  tst r3,r3 */
    t = r4 == 0;
    /* 8c07c2c8  bf/s 0x8c07c2d2; 8c07c2ca  mov.l r4,@(12,r15) */
    wr32(r15 + 12u, r4);
    if (t) {
        /* 8c07c2cc  mov.l @(0x8c07c3b0),r2 */
        /* 8c07c2ce  mov.l @r2,r3 */
        /* 8c07c2d0  mov.l r3,@(12,r15) */
        wr32(r15 + 12u, rd32(0x8c1128b8u));
    }
    /* 8c07c2d2  mov.l @(0x8c07c3c4),r12 */
    r12 = 0x8c0ad6d0u;
    /* 8c07c2d4  mov #1,r1 */
    /* 8c07c2d6  mov.l @(0x8c07c3b4),r3 */
    /* 8c07c2d8  mov.l @(0x8c07c3c8),r13 */
    r13 = 0x8c1128c4u;
    /* 8c07c2da  mov.l @(0x8c07c3c0),r11 */
    r11 = 0x8c0a7804u;
    /* 8c07c2dc  mov.l @(0x8c07c3b8),r8 */
    r8 = 0x8c1128f0u;
    /* 8c07c2de  mov.l @(0x8c07c3bc),r10 */
    r10 = 0x8c0ad6a0u;
    /* 8c07c2e0  mov.l r1,@r3 */
    wr32(0x8c0ad6c0u, 0x1u);
    /* 8c07c2e2  mov.b @r12,r0 */
    /* 8c07c2e4  extu.b r0,r0 */
    r0 = (u32)(s32)(s8)rd8(0x8c0ad6d0u) & 0xffu;
    /* 8c07c2e6  cmp/eq #1,r0 */
    t = r0 == 0x1u;
    /* 8c07c2e8  bt/s 0x8c07c2f8; 8c07c2ea  mov.l @r8,r4 */
    r4 = rd32(r8);
    /* 8c07c2ec  cmp/eq #2,r0 */
    /* 8c07c2ee  bt 0x8c07c2f8 */
    /* 8c07c2f0  cmp/eq #3,r0 */
    /* 8c07c2f2  bt 0x8c07c2f8 */
    if (t || r0 == 0x2u || r0 == 0x3u) {
        /* 8c07c2f8  tst r4,r4 */
        /* 8c07c2fa  bt 0x8c07c304 */
        if (r4 == 0) {
            /* 8c07c304  mov #4,r0 */
            /* 8c07c306  mov.l @(0x8c07c3b0),r2 */
            r2 = 0x8c1128b8u;
            /* 8c07c308  fmov.s @(r0,r11),fr3 */
            /* 8c07c30a  ftrc fr3,fpul */
            fpul = (u32)sh4_ftrc(rdf32(r11 + 0x4u));
            /* 8c07c30c  fmov.s @r11,fr3 */
            fr3 = rdf32(r11);
            /* 8c07c30e  sts fpul,r6 */
            r6 = fpul;
            /* 8c07c310  ftrc fr3,fpul */
            fpul = (u32)sh4_ftrc(fr3);
            /* 8c07c312  sts fpul,r5 */
            r5 = fpul;
            /* 8c07c314  bsr 0x8c07c768; 8c07c316  mov.l @r2,r4 */
            r4 = rd32(r2);
            sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            r0 = tc_call(0x8c07c768u, &a);
            r8 = sh4_r(8); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c07c318  mov r0,r3 */
            /* 8c07c31a  tst r3,r3 */
            t = r0 == 0;
            /* 8c07c31c  bt/s 0x8c07c326; 8c07c31e  mov.l r0,@r13 */
            wr32(r13, r0);
            if (t) {
                /* 8c07c326  mov #-2,r1 */
                r1 = 0xfffffffeu;
                /* 8c07c328  bra 0x8c07c332; 8c07c32a  mov.l r1,@r10 */
                wr32(r10, r1);
            } else {
                /* 8c07c320  mov #-1,r3 */
                r3 = 0xffffffffu;
                /* 8c07c322  bra 0x8c07c332; 8c07c324  mov.l r3,@r10 */
                wr32(r10, r3);
            }
        } else {
            /* 8c07c2fc  mov #-1,r1 */
            r1 = 0xffffffffu;
            /* 8c07c2fe  mov.l r4,@r13 */
            wr32(r13, r4);
            /* 8c07c300  bra 0x8c07c332; 8c07c302  mov.l r1,@r10 */
            wr32(r10, r1);
        }
    } else {
        /* 8c07c2f4  bra 0x8c07c32c; 8c07c2f6  nop */
        /* 8c07c32c  bsr 0x8c07c1b4; 8c07c32e  mov.l @(12,r15),r4 */
        r4 = rd32(r15 + 12u);
        sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        r0 = tc_call(0x8c07c1b4u, &a);
        r8 = sh4_r(8); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c07c330  mov.l r0,@r10 */
        wr32(r10, r0);
    }
    /* 8c07c332  mov.l @(0x8c07c3cc),r3 */
    /* 8c07c334  mov #0,r9 */
    r9 = 0x0u;
    /* 8c07c336  mov.l @r3,r0 */
    /* 8c07c338  tst #0x03,r0 */
    t = (rd32(0x8c0fc48cu) & 0x03u) == 0;
    /* 8c07c33a  bt/s 0x8c07c358; 8c07c33c  mov.l @r13,r4 */
    r4 = rd32(r13);
    if (!t) {
        /* 8c07c33e  mov.l @r10,r2 */
        r2 = rd32(r10);
        /* 8c07c340  mov #-2,r1 */
        /* 8c07c342  mov.l @(0x8c07c3d0),r5 */
        r5 = 0x8c1128bcu;
        /* 8c07c344  cmp/gt r1,r2 */
        /* 8c07c346  bf 0x8c07c356 */
        if ((s32)r2 <= (s32)0xfffffffeu) {
            /* 8c07c356  mov.l r9,@r5 */
            wr32(r5, r9);
        } else {
            /* 8c07c348  mov.l @r5,r2 */
            /* 8c07c34a  cmp/eq r2,r4 */
            /* 8c07c34c  bt 0x8c07c358 */
            if (r4 != rd32(r5)) {
                /* 8c07c34e  bsr 0x8c07c8d8; 8c07c350  nop */
                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                r0 = tc_call(0x8c07c8d8u, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c07c352  bra 0x8c07c358; 8c07c354  nop */
            }
        }
    }
    /* 8c07c358  mov.l @r10,r0 */
    r0 = rd32(r10);
    /* 8c07c35a  mov.l @(0x8c07c3d4),r1 */
    /* 8c07c35c  mov.b @r12,r5 */
    r5 = (u32)(s32)(s8)rd8(r12);
    /* 8c07c35e  mov.l @r13,r4 */
    r4 = rd32(r13);
    /* 8c07c360  cmp/eq r1,r0 */
    t = r0 == 0x70000000u;
    /* 8c07c362  mov.l @r8,r6 */
    r6 = rd32(r8);
    /* 8c07c364  bt/s 0x8c07c3f4; 8c07c366  extu.b r5,r5 */
    r5 = r5 & 0xffu;
    if (t) {
        /* 8c07c3f4  mov.l @(0x8c07c4f0),r2 */
        /* 8c07c3f6  mov.l @(0x8c07c4ec),r5 */
        /* 8c07c3f8  jsr @r2; 8c07c3fa  nop */
        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = 0x70000000u;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        r0 = tc_call(0x8c077098u, &a);
        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c07c3fc  mov r0,r4 */
        r4 = r0;
        /* 8c07c3fe  tst r4,r4 */
        /* 8c07c400  bt 0x8c07c40a */
        if (r0 != 0) {
            /* 8c07c402  mov.l @(20,r4),r2 */
            /* 8c07c404  mov #-2,r3 */
            /* 8c07c406  and r3,r2 */
            /* 8c07c408  mov.l r2,@(20,r4) */
            wr32(r4 + 20u, (rd32(r4 + 20u) & 0xfffffffeu));
        }
        /* 8c07c40a  mov.l @(0x8c07c4f4),r5 */
        r5 = 0x8c1128c8u;
        /* 8c07c40c  mov.l @r13,r4 */
        r4 = rd32(r13);
        /* 8c07c40e  mov.l @r5,r3 */
        /* 8c07c410  cmp/eq r3,r4 */
        t = r4 == rd32(0x8c1128c8u);
        /* 8c07c412  bf/s 0x8c07c41e; 8c07c414  mov #92,r0 */
        r0 = 0x5cu;
        if (t) {
            /* 8c07c416  mov.l @(0x8c07c4f8),r2 */
            /* 8c07c418  mov #-1,r1 */
            /* 8c07c41a  mov.l r1,@r2 */
            wr32(0x8c0ad6b8u, 0xffffffffu);
            /* 8c07c41c  mov.l r9,@r5 */
            wr32(r5, r9);
        }
        /* 8c07c41e  mov.l @(r0,r4),r2 */
        /* 8c07c420  mov #1,r1 */
        /* 8c07c422  mov.w @(0x8c07c4ea),r3 */
        /* 8c07c424  or r3,r2 */
        /* 8c07c426  mov.l r2,@(r0,r4) */
        wr32(r0 + r4, (rd32(r0 + r4) | 0x400u));
        /* 8c07c428  mov.l @(0x8c07c4fc),r0 */
        /* 8c07c42a  mov.l r1,@r0 */
        wr32(0x8c1128ccu, 0x1u);
        /* 8c07c42c  mov.l @(0x8c07c500),r1 */
        /* 8c07c42e  mov.l @r1,r2 */
        /* 8c07c430  tst r2,r2 */
        /* 8c07c432  bf 0x8c07c438 */
        if (rd32(0x8c0fc48cu) != 0) {
            do {
                /* 8c07c438  mov.l @(0x8c07c504),r3 */
                /* 8c07c43a  jsr @r3; 8c07c43c  nop */
                a.r[0] = 0;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                r0 = tc_call(0x8c04f1feu, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c07c43e  mov.l @(0x8c07c500),r3 */
                /* 8c07c440  mov.l @r3,r2 */
                /* 8c07c442  tst r2,r2 */
                /* 8c07c444  bf 0x8c07c438 */
            } while (rd32(0x8c0fc48cu) != 0);
            /* 8c07c446  bra 0x8c07c5e6; 8c07c448  nop */
        } else {
            /* 8c07c434  bra 0x8c07c5e6; 8c07c436  nop */
        }
    } else {
        /* 8c07c368  mov.l @(0x8c07c3d8),r1 */
        /* 8c07c36a  cmp/eq r1,r0 */
        /* 8c07c36c  bt 0x8c07c44a */
        if (r0 == 0x70000001u) {
            /* 8c07c44a  mov.l @(0x8c07c508),r2 */
            /* 8c07c44c  mov.l @r2,r3 */
            /* 8c07c44e  cmp/eq r4,r3 */
            /* 8c07c450  bf 0x8c07c456 */
            if (rd32(0x8c1128c0u) != r4) {
                /* 8c07c456  bsr 0x8c07c8d8; 8c07c458  nop */
                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                r0 = tc_call(0x8c07c8d8u, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c07c45a  mov #92,r1 */
                /* 8c07c45c  mov.l @r13,r2 */
                /* 8c07c45e  mov.l @(0x8c07c508),r3 */
                /* 8c07c460  mov.l r2,@r3 */
                wr32(0x8c1128c0u, rd32(r13));
                /* 8c07c462  mov.l @r13,r0 */
                /* 8c07c464  mov.l @(r0,r1),r0 */
                r0 = rd32(rd32(r13) + 0x5cu);
                /* 8c07c466  tst #0x08,r0 */
                /* 8c07c468  bt 0x8c07c47a */
                if ((r0 & 0x08u) == 0) {
                    /* 8c07c47a  mov.l @r13,r0 */
                    r0 = rd32(r13);
                    /* 8c07c47c  mov #60,r2 */
                    /* 8c07c47e  fmov.s @r11,fr2 */
                    fr2 = rdf32(r11);
                    /* 8c07c480  fmov.s @(r0,r2),fr3 */
                    fr3 = rdf32(r0 + 0x3cu);
                    /* 8c07c482  mov.l @(0x8c07c50c),r0 */
                    r0 = 0x8c1129e8u;
                    /* 8c07c484  fsub fr3,fr2 */
                    fr2 = fr2 - fr3;
                    /* 8c07c486  fmov.s fr2,@r0 */
                    wrf32(r0, fr2);
                } else {
                    /* 8c07c46a  mov.l @r13,r2 */
                    r2 = rd32(r13);
                    /* 8c07c46c  mov #68,r0 */
                    /* 8c07c46e  fmov.s @r11,fr2 */
                    fr2 = rdf32(r11);
                    /* 8c07c470  fmov.s @(r0,r2),fr3 */
                    fr3 = rdf32(r2 + 0x44u);
                    /* 8c07c472  mov.l @(0x8c07c50c),r2 */
                    r2 = 0x8c1129e8u;
                    /* 8c07c474  fsub fr3,fr2 */
                    fr2 = fr2 - fr3;
                    /* 8c07c476  bra 0x8c07c488; 8c07c478  fmov.s fr2,@r2 */
                    wrf32(r2, fr2);
                }
                /* 8c07c488  mov.l @r13,r0 */
                /* 8c07c48a  mov #92,r1 */
                /* 8c07c48c  mov.l @(r0,r1),r0 */
                r0 = rd32(rd32(r13) + 0x5cu);
                /* 8c07c48e  tst #0x20,r0 */
                /* 8c07c490  bt 0x8c07c49c */
                if ((r0 & 0x20u) == 0) {
                    /* 8c07c49c  mov.l @r13,r0 */
                    /* 8c07c49e  mov #64,r2 */
                    /* 8c07c4a0  fmov.s @(r0,r2),fr3 */
                    fr3 = rdf32(rd32(r13) + 0x40u);
                } else {
                    /* 8c07c492  mov.l @r13,r2 */
                    /* 8c07c494  mov #72,r0 */
                    /* 8c07c496  fmov.s @(r0,r2),fr3 */
                    fr3 = rdf32(rd32(r13) + 0x48u);
                    /* 8c07c498  bra 0x8c07c4a2; 8c07c49a  nop */
                }
                /* 8c07c4a2  mov #4,r0 */
                /* 8c07c4a4  mov.l @(0x8c07c510),r3 */
                r3 = 0x8c1129ecu;
                /* 8c07c4a6  fmov.s @(r0,r11),fr2 */
                /* 8c07c4a8  fsub fr3,fr2 */
                fr2 = rdf32(r11 + 0x4u) - fr3;
                /* 8c07c4aa  bra 0x8c07c5e6; 8c07c4ac  fmov.s fr2,@r3 */
                wrf32(r3, fr2);
            } else {
                /* 8c07c452  bra 0x8c07c5e6; 8c07c454  nop */
            }
        } else {
            /* 8c07c36e  mov.l @(0x8c07c3dc),r1 */
            /* 8c07c370  cmp/eq r1,r0 */
            /* 8c07c372  bf 0x8c07c378 */
            if (r0 != 0x70000005u) {
                /* 8c07c378  mov.l @(0x8c07c3e0),r1 */
                /* 8c07c37a  cmp/eq r1,r0 */
                /* 8c07c37c  bf 0x8c07c382 */
                if (r0 != 0x70000002u) {
                    /* 8c07c382  mov.l @(0x8c07c3e4),r1 */
                    /* 8c07c384  cmp/eq r1,r0 */
                    /* 8c07c386  bf 0x8c07c38c */
                    if (r0 != 0x70000003u) {
                        /* 8c07c38c  mov.l @(0x8c07c3e8),r1 */
                        /* 8c07c38e  cmp/eq r1,r0 */
                        /* 8c07c390  bf 0x8c07c396 */
                        if (r0 != 0x70000004u) {
                            /* 8c07c396  mov.l @(0x8c07c3ec),r1 */
                            /* 8c07c398  cmp/eq r1,r0 */
                            /* 8c07c39a  bf 0x8c07c3a0 */
                            if (r0 != 0x70000006u) {
                                /* 8c07c3a0  mov.l @(0x8c07c3f0),r1 */
                                /* 8c07c3a2  cmp/eq r1,r0 */
                                /* 8c07c3a4  bf 0x8c07c3aa */
                                if (r0 != 0x70000007u) {
                                    /* 8c07c3aa  bra 0x8c07c530; 8c07c3ac  nop */
                                    /* 8c07c530  tst r6,r6 */
                                    /* 8c07c532  bf 0x8c07c5e6 */
                                    /* 8c07c534  mov.l @(0x8c07c630),r2 */
                                    /* 8c07c536  mov.l @r2,r3 */
                                    /* 8c07c538  tst r3,r3 */
                                    /* 8c07c53a  bf 0x8c07c5e6 */
                                    /* 8c07c53c  mov.l @(0x8c07c634),r3 */
                                    /* 8c07c53e  mov.l @r3,r0 */
                                    /* 8c07c540  cmp/eq #-1,r0 */
                                    /* 8c07c542  bf 0x8c07c5e6 */
                                    if (r6 == 0 && rd32(0x8c0ad6bcu) == 0 && rd32(0x8c0ad6b8u) == 0xffffffffu) {
                                        /* 8c07c544  tst r4,r4 */
                                        /* 8c07c546  bt 0x8c07c5d8 */
                                        /* 8c07c548  mov #92,r0 */
                                        /* 8c07c54a  mov.l @(0x8c07c638),r3 */
                                        /* 8c07c54c  mov.l @(r0,r4),r2 */
                                        /* 8c07c54e  tst r3,r2 */
                                        /* 8c07c550  bt 0x8c07c5d8 */
                                        if (r4 == 0 || (rd32(r4 + 0x5cu) & 0x00020000u) == 0) {
                                            /* 8c07c5d8  tst r5,r5 */
                                            /* 8c07c5da  bt 0x8c07c5e6 */
                                            if (r5 != 0) {
                                                /* 8c07c5dc  mov.l @(0x8c07c648),r3 */
                                                /* 8c07c5de  mov.l @(0x8c07c640),r4 */
                                                /* 8c07c5e0  jsr @r3; 8c07c5e2  nop */
                                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                                a.r[0] = 0x8c1129acu;
                                                a.r[1] = 0;
                                                a.r[2] = 0;
                                                a.r[3] = 0;
                                                a.fr[0] = 0;
                                                a.fr[1] = 0;
                                                r0 = tc_call(0x8c054cfcu, &a);
                                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                                /* 8c07c5e4  mov.b r9,@r12 */
                                                wr8(r12, (u8)r9);
                                            }
                                        } else {
                                            /* 8c07c552  mova @(0x8c07c63c),r0 */
                                            /* 8c07c554  fmov.s @r11,fr3 */
                                            fr3 = rdf32(r11);
                                            /* 8c07c556  fmov.s @r0,fr4 */
                                            fr4 = rdf32(0x8c07c63cu);
                                            /* 8c07c558  mov #68,r0 */
                                            /* 8c07c55a  fmov.s @(r0,r4),fr2 */
                                            /* 8c07c55c  fsub fr3,fr2 */
                                            fr2 = rdf32(r4 + 0x44u) - fr3;
                                            /* 8c07c55e  fcmp/gt fr4,fr2 */
                                            /* 8c07c560  bt 0x8c07c566 */
                                            if (fr2 > fr4) {
                                                /* 8c07c566  mov #0,r3 */
                                                r3 = 0x0u;
                                            } else {
                                                /* 8c07c562  bra 0x8c07c568; 8c07c564  mov #1,r3 */
                                                r3 = 0x1u;
                                            }
                                            /* 8c07c568  mov #4,r0 */
                                            /* 8c07c56a  mov.b r3,@r15 */
                                            wr8(r15, (u8)r3);
                                            /* 8c07c56c  fmov.s @(r0,r11),fr3 */
                                            /* 8c07c56e  mov #72,r0 */
                                            /* 8c07c570  fmov.s @(r0,r4),fr2 */
                                            /* 8c07c572  fsub fr3,fr2 */
                                            fr2 = rdf32(r4 + 0x48u) - rdf32(r11 + 0x4u);
                                            /* 8c07c574  fcmp/gt fr4,fr2 */
                                            /* 8c07c576  bt 0x8c07c57c */
                                            if (fr2 > fr4) {
                                                /* 8c07c57c  mov #0,r2 */
                                                r2 = 0x0u;
                                            } else {
                                                /* 8c07c578  bra 0x8c07c57e; 8c07c57a  mov #2,r2 */
                                                r2 = 0x2u;
                                            }
                                            /* 8c07c57e  mov.b @r15,r3 */
                                            /* 8c07c580  or r2,r3 */
                                            r3 = (u32)(s32)(s8)rd8(r15) | r2;
                                            /* 8c07c582  mov.b r3,@r15 */
                                            wr8(r15, (u8)r3);
                                            /* 8c07c584  extu.b r3,r3 */
                                            /* 8c07c586  cmp/eq r5,r3 */
                                            /* 8c07c588  bt 0x8c07c5c0 */
                                            if ((r3 & 0xffu) != r5) {
                                                /* 8c07c58a  tst r5,r5 */
                                                /* 8c07c58c  bf 0x8c07c596 */
                                                if (r5 == 0) {
                                                    /* 8c07c58e  mov.l @(0x8c07c644),r3 */
                                                    /* 8c07c590  mov.l @(0x8c07c640),r4 */
                                                    /* 8c07c592  jsr @r3; 8c07c594  nop */
                                                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                                    a.r[0] = 0x8c1129acu;
                                                    a.r[1] = 0;
                                                    a.r[2] = 0;
                                                    a.r[3] = 0;
                                                    a.fr[0] = 0;
                                                    a.fr[1] = 0;
                                                    r0 = tc_call(0x8c054cecu, &a);
                                                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                                }
                                                /* 8c07c596  mov.b @r15,r2 */
                                                /* 8c07c598  mov.b r2,@r12 */
                                                wr8(r12, (u8)rd8(r15));
                                                /* 8c07c59a  mov.b @r12,r3 */
                                                /* 8c07c59c  tst r3,r3 */
                                                /* 8c07c59e  bf 0x8c07c5ac */
                                                if ((u32)(s32)(s8)rd8(r12) != 0) {
                                                    /* 8c07c5ac  mov.b @r12,r4 */
                                                    /* 8c07c5ae  mov #56,r3 */
                                                    /* 8c07c5b0  mov.l @(0x8c07c648),r1 */
                                                    /* 8c07c5b2  extu.b r4,r4 */
                                                    r4 = (u32)(s32)(s8)rd8(r12) & 0xffu;
                                                    /* 8c07c5b4  mov.l @(0x8c07c64c),r2 */
                                                    r2 = 0x8c1128f8u;
                                                    /* 8c07c5b6  add #-1,r4 */
                                                    r4 -= 1u;
                                                    /* 8c07c5b8  mul.l r3,r4 */
                                                    /* 8c07c5ba  sts macl,r4 */
                                                    r4 = (r4 * 0x38u);
                                                    /* 8c07c5bc  jsr @r1; 8c07c5be  add r2,r4 */
                                                    r4 += r2;
                                                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                                    a.r[0] = r4;
                                                    a.r[1] = 0;
                                                    a.r[2] = 0;
                                                    a.r[3] = 0;
                                                    a.fr[0] = 0;
                                                    a.fr[1] = 0;
                                                    r0 = tc_call(0x8c054cfcu, &a);
                                                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                                } else {
                                                    /* 8c07c5a0  mov.l @(0x8c07c648),r3 */
                                                    /* 8c07c5a2  mov.l @(0x8c07c640),r4 */
                                                    r4 = 0x8c1129acu;
                                                    /* 8c07c5a4  jsr @r3; 8c07c5a6  nop */
                                                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                                    a.r[0] = 0x8c1129acu;
                                                    a.r[1] = 0;
                                                    a.r[2] = 0;
                                                    a.r[3] = 0;
                                                    a.fr[0] = 0;
                                                    a.fr[1] = 0;
                                                    r0 = tc_call(0x8c054cfcu, &a);
                                                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                                    /* 8c07c5a8  bra 0x8c07c5c0; 8c07c5aa  nop */
                                                }
                                            }
                                            /* 8c07c5c0  mov.b @r12,r3 */
                                            /* 8c07c5c2  tst r3,r3 */
                                            /* 8c07c5c4  bt 0x8c07c5e6 */
                                            /* 8c07c5c6  mov.l @(0x8c07c650),r1 */
                                            /* 8c07c5c8  mov.l @r1,r0 */
                                            /* 8c07c5ca  tst #0x03,r0 */
                                            /* 8c07c5cc  bt 0x8c07c5e6 */
                                            if ((u32)(s32)(s8)rd8(r12) != 0 && (rd32(0x8c0fc48cu) & 0x03u) != 0) {
                                                /* 8c07c5ce  bsr 0x8c07c8d8; 8c07c5d0  mov.l @r13,r4 */
                                                r4 = rd32(r13);
                                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                                a.r[0] = r4;
                                                a.r[1] = 0;
                                                a.r[2] = 0;
                                                a.r[3] = 0;
                                                a.fr[0] = 0;
                                                a.fr[1] = 0;
                                                r0 = tc_call(0x8c07c8d8u, &a);
                                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                                /* 8c07c5d2  mov.l @r13,r3 */
                                                r3 = rd32(r13);
                                                /* 8c07c5d4  bra 0x8c07c5e6; 8c07c5d6  mov.l r3,@r8 */
                                                wr32(r8, r3);
                                            }
                                        }
                                    }
                                } else {
                                    /* 8c07c3a6  bra 0x8c07c526; 8c07c3a8  nop */
                                    /* 8c07c526  mov.l @(0x8c07c62c),r2 */
                                    /* 8c07c528  jsr @r2; 8c07c52a  nop */
                                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                    a.r[0] = r4;
                                    a.r[1] = 0;
                                    a.r[2] = 0;
                                    a.r[3] = 0;
                                    a.fr[0] = 0;
                                    a.fr[1] = 0;
                                    r0 = tc_call(0x8c07d68cu, &a);
                                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                    /* 8c07c52c  bra 0x8c07c5e6; 8c07c52e  nop */
                                }
                            } else {
                                /* 8c07c39c  bra 0x8c07c51c; 8c07c39e  nop */
                                /* 8c07c51c  mov.l @(0x8c07c628),r2 */
                                /* 8c07c51e  jsr @r2; 8c07c520  nop */
                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                a.r[0] = r4;
                                a.r[1] = 0;
                                a.r[2] = 0;
                                a.r[3] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                r0 = tc_call(0x8c07d570u, &a);
                                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                /* 8c07c522  bra 0x8c07c5e6; 8c07c524  nop */
                            }
                        } else {
                            /* 8c07c392  bra 0x8c07c4e2; 8c07c394  nop */
                            /* 8c07c4e2  bsr 0x8c07d3f6; 8c07c4e4  nop */
                            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                            a.r[0] = r4;
                            a.r[1] = 0;
                            a.r[2] = 0;
                            a.r[3] = 0;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            r0 = tc_call(0x8c07d3f6u, &a);
                            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            /* 8c07c4e6  bra 0x8c07c5e6; 8c07c4e8  nop */
                        }
                    } else {
                        /* 8c07c388  bra 0x8c07c4ce; 8c07c38a  nop */
                        /* 8c07c4ce  bsr 0x8c07d154; 8c07c4d0  nop */
                        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = r4;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        r0 = tc_call(0x8c07d154u, &a);
                        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c07c4d2  mov.l @(0x8c07c518),r2 */
                        /* 8c07c4d4  mov #-2,r1 */
                        /* 8c07c4d6  mov.l @r2,r3 */
                        r3 = rd32(0x8c0ad6a4u);
                        /* 8c07c4d8  mov.l @(20,r3),r0 */
                        /* 8c07c4da  and r1,r0 */
                        /* 8c07c4dc  mov.l r0,@(20,r3) */
                        wr32(r3 + 20u, (rd32(r3 + 20u) & 0xfffffffeu));
                        /* 8c07c4de  bra 0x8c07c5e6; 8c07c4e0  nop */
                    }
                } else {
                    /* 8c07c37e  bra 0x8c07c4c4; 8c07c380  nop */
                    /* 8c07c4c4  mov.l @(0x8c07c514),r2 */
                    /* 8c07c4c6  jsr @r2; 8c07c4c8  mov #0,r4 */
                    r4 = 0x0u;
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = 0x0u;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    r0 = tc_call(0x8c04ea24u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c07c4ca  bra 0x8c07c5e6; 8c07c4cc  nop */
                }
            } else {
                /* 8c07c374  bra 0x8c07c4ae; 8c07c376  nop */
                /* 8c07c4ae  cmp/eq r4,r6 */
                /* 8c07c4b0  bf 0x8c07c4b6 */
                if (r6 != r4) {
                    /* 8c07c4b6  bsr 0x8c07c8d8; 8c07c4b8  nop */
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    r0 = tc_call(0x8c07c8d8u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c07c4ba  mov.l @r13,r3 */
                    r3 = rd32(r13);
                    /* 8c07c4bc  mov #4,r2 */
                    r2 = 0x4u;
                    /* 8c07c4be  mov.l r3,@r8 */
                    wr32(r8, r3);
                    /* 8c07c4c0  bra 0x8c07c5e6; 8c07c4c2  mov.b r2,@r12 */
                    wr8(r12, (u8)r2);
                } else {
                    /* 8c07c4b2  bra 0x8c07c5e6; 8c07c4b4  nop */
                }
            }
        }
    }
    /* 8c07c5e6  mov.l @(0x8c07c650),r3 */
    /* 8c07c5e8  mov.l @(0x8c07c654),r2 */
    /* 8c07c5ea  mov.l @r3,r0 */
    r0 = rd32(0x8c0fc48cu);
    /* 8c07c5ec  mov.l @r2,r4 */
    r4 = rd32(0x8c1128c0u);
    /* 8c07c5ee  and #0x03,r0 */
    r0 &= 0x03u;
    /* 8c07c5f0  mov r0,r5 */
    r5 = r0;
    /* 8c07c5f2  mov #4,r0 */
    /* 8c07c5f4  fmov.s @(r0,r11),fr3 */
    fr3 = rdf32(r11 + 0x4u);
    /* 8c07c5f6  mov #4,r0 */
    r0 = 0x4u;
    /* 8c07c5f8  tst r4,r4 */
    t = r4 == 0;
    /* 8c07c5fa  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c07c5fc  mov #8,r0 */
    r0 = 0x8u;
    /* 8c07c5fe  fmov.s @r11,fr3 */
    fr3 = rdf32(r11);
    /* 8c07c600  bt/s 0x8c07c660; 8c07c602  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    if (t) {
        /* 8c07c660  mov.l @r8,r4 */
        r4 = rd32(r8);
        /* 8c07c662  tst r4,r4 */
        /* 8c07c664  bt 0x8c07c710 */
        if (r4 != 0) {
            /* 8c07c666  tst r5,r5 */
            /* 8c07c668  bt 0x8c07c704 */
            if (r5 == 0) {
                /* 8c07c704  mov.l r9,@r8 */
                wr32(r8, r9);
                /* 8c07c706  mov.b @r12,r0 */
                /* 8c07c708  extu.b r0,r0 */
                r0 = (u32)(s32)(s8)rd8(r12) & 0xffu;
                /* 8c07c70a  cmp/eq #4,r0 */
                /* 8c07c70c  bf 0x8c07c710 */
                if (r0 == 0x4u) {
                    /* 8c07c70e  mov.b r9,@r12 */
                    wr8(r12, (u8)r9);
                }
            } else {
                /* 8c07c66a  mova @(0x8c07c758),r0 */
                /* 8c07c66c  fldi1 fr7 */
                fr7 = 1.0f;
                /* 8c07c66e  fmov.s @r0,fr4 */
                fr4 = rdf32(0x8c07c758u);
                /* 8c07c670  fadd fr7,fr7 */
                fr7 = fr7 + fr7;
                /* 8c07c672  mov.w @(0x8c07c750),r0 */
                /* 8c07c674  mov.l @(0x8c07c754),r5 */
                /* 8c07c676  fmov.s @(r0,r5),fr6 */
                fr6 = rdf32(0x8c0fcdf8u);
                /* 8c07c678  add #4,r0 */
                /* 8c07c67a  fmov.s @(r0,r5),fr5 */
                fr5 = rdf32(0x8c0fcdfcu);
                /* 8c07c67c  mov.b @r12,r0 */
                r0 = (u32)(s32)(s8)rd8(r12);
                /* 8c07c67e  fmul fr7,fr6 */
                fr6 = fr6 * fr7;
                /* 8c07c680  extu.b r0,r0 */
                r0 = r0 & 0xffu;
                /* 8c07c682  cmp/eq #1,r0 */
                t = r0 == 0x1u;
                /* 8c07c684  bt/s 0x8c07c690; 8c07c686  fmul fr7,fr5 */
                fr5 = fr5 * fr7;
                if (t) {
                    /* 8c07c690  mov #60,r0 */
                    /* 8c07c692  fmov.s @(r0,r4),fr3 */
                    /* 8c07c694  mov #8,r0 */
                    /* 8c07c696  fmov.s @(r0,r15),fr2 */
                    /* 8c07c698  fsub fr3,fr2 */
                    /* 8c07c69a  fmov fr2,fr3 */
                    /* 8c07c69c  fadd fr4,fr3 */
                    /* 8c07c69e  fdiv fr6,fr3 */
                    /* 8c07c6a0  ftrc fr3,fpul */
                    fpul = (u32)sh4_ftrc((((rdf32(r15 + 0x8u) - rdf32(r4 + 0x3cu)) + fr4) / fr6));
                    /* 8c07c6a2  sts fpul,r5 */
                    /* 8c07c6a4  add #1,r5 */
                    r5 = fpul + 1u;
                    /* 8c07c6a6  bra 0x8c07c6f0; 8c07c6a8  mov.l @(40,r4),r6 */
                    r6 = rd32(r4 + 40u);
                } else {
                    /* 8c07c688  cmp/eq #2,r0 */
                    /* 8c07c68a  bt 0x8c07c6aa */
                    if (r0 == 0x2u) {
                        /* 8c07c6aa  mov #64,r0 */
                        /* 8c07c6ac  fmov.s @(r0,r4),fr3 */
                        /* 8c07c6ae  mov #4,r0 */
                        /* 8c07c6b0  fmov.s @(r0,r15),fr2 */
                        /* 8c07c6b2  fsub fr3,fr2 */
                        /* 8c07c6b4  fmov fr2,fr3 */
                        /* 8c07c6b6  fadd fr4,fr3 */
                        /* 8c07c6b8  fdiv fr5,fr3 */
                        /* 8c07c6ba  ftrc fr3,fpul */
                        fpul = (u32)sh4_ftrc((((rdf32(r15 + 0x4u) - rdf32(r4 + 0x40u)) + fr4) / fr5));
                        /* 8c07c6bc  sts fpul,r6 */
                        /* 8c07c6be  add #1,r6 */
                        r6 = fpul + 1u;
                        /* 8c07c6c0  bra 0x8c07c6f0; 8c07c6c2  mov.l @(36,r4),r5 */
                        r5 = rd32(r4 + 36u);
                    } else {
                        /* 8c07c68c  bra 0x8c07c6c4; 8c07c68e  nop */
                        /* 8c07c6c4  mov #60,r0 */
                        /* 8c07c6c6  fmov.s @(r0,r4),fr3 */
                        /* 8c07c6c8  mov #8,r0 */
                        /* 8c07c6ca  fmov.s @(r0,r15),fr2 */
                        /* 8c07c6cc  mov #64,r0 */
                        /* 8c07c6ce  fsub fr3,fr2 */
                        /* 8c07c6d0  fmov fr2,fr3 */
                        /* 8c07c6d2  fadd fr4,fr3 */
                        /* 8c07c6d4  fdiv fr6,fr3 */
                        /* 8c07c6d6  ftrc fr3,fpul */
                        fpul = (u32)sh4_ftrc((((rdf32(r15 + 0x8u) - rdf32(r4 + 0x3cu)) + fr4) / fr6));
                        /* 8c07c6d8  fmov.s @(r0,r4),fr3 */
                        /* 8c07c6da  mov #4,r0 */
                        /* 8c07c6dc  fmov.s @(r0,r15),fr2 */
                        /* 8c07c6de  fsub fr3,fr2 */
                        fr2 = rdf32(r15 + 0x4u) - rdf32(r4 + 0x40u);
                        /* 8c07c6e0  sts fpul,r5 */
                        /* 8c07c6e2  add #1,r5 */
                        r5 = fpul + 1u;
                        /* 8c07c6e4  fmov fr2,fr3 */
                        /* 8c07c6e6  fadd fr4,fr3 */
                        /* 8c07c6e8  fdiv fr5,fr3 */
                        /* 8c07c6ea  ftrc fr3,fpul */
                        fpul = (u32)sh4_ftrc(((fr2 + fr4) / fr5));
                        /* 8c07c6ec  sts fpul,r6 */
                        /* 8c07c6ee  add #1,r6 */
                        r6 = fpul + 1u;
                    }
                }
                /* 8c07c6f0  mov.l @(36,r4),r3 */
                /* 8c07c6f2  cmp/eq r3,r5 */
                /* 8c07c6f4  bf 0x8c07c6fc */
                /* 8c07c6f6  mov.l @(40,r4),r1 */
                /* 8c07c6f8  cmp/eq r1,r6 */
                /* 8c07c6fa  bt 0x8c07c710 */
                if (r5 != rd32(r4 + 36u) || r6 != rd32(r4 + 40u)) {
                    /* 8c07c6fc  bsr 0x8c07ca3c; 8c07c6fe  mov #1,r7 */
                    r7 = 0x1u;
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = 0x1u;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    r0 = tc_call(0x8c07ca3cu, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                    /* 8c07c700  bra 0x8c07c710; 8c07c702  nop */
                }
            }
        }
    } else {
        /* 8c07c604  tst r5,r5 */
        /* 8c07c606  bt 0x8c07c622 */
        if (r5 == 0) {
            /* 8c07c622  mov.l @(0x8c07c654),r1 */
            r1 = 0x8c1128c0u;
            /* 8c07c624  bra 0x8c07c710; 8c07c626  mov.l r9,@r1 */
            wr32(r1, r9);
        } else {
            /* 8c07c608  mov.l @(0x8c07c658),r1 */
            /* 8c07c60a  mov #4,r0 */
            /* 8c07c60c  fmov.s @(r0,r15),fr5 */
            /* 8c07c60e  mov #8,r0 */
            /* 8c07c610  fmov.s @r1,fr3 */
            /* 8c07c612  mov.l @(0x8c07c65c),r3 */
            /* 8c07c614  fsub fr3,fr5 */
            fr5 = rdf32(r15 + 0x4u) - rdf32(0x8c1129ecu);
            /* 8c07c616  fmov.s @(r0,r15),fr4 */
            fr4 = rdf32(r15 + 0x8u);
            /* 8c07c618  fmov.s @r3,fr2 */
            fr2 = rdf32(0x8c1129e8u);
            /* 8c07c61a  bsr 0x8c07c964; 8c07c61c  fsub fr2,fr4 */
            fr4 = fr4 - fr2;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = 0;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            r0 = tc_call(0x8c07c964u, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
            /* 8c07c61e  bra 0x8c07c710; 8c07c620  nop */
        }
    }
    /* 8c07c710  mov.l @r13,r12 */
    r12 = rd32(r13);
    /* 8c07c712  tst r12,r12 */
    /* 8c07c714  bt 0x8c07c726 */
    if (r12 != 0) {
        /* 8c07c716  mov #124,r0 */
        r0 = 0x7cu;
        /* 8c07c718  mov.l @(r0,r12),r2 */
        /* 8c07c71a  tst r2,r2 */
        /* 8c07c71c  bt 0x8c07c726 */
        if (rd32(r12 + 0x7cu) != 0) {
            /* 8c07c71e  mov.l @r10,r5 */
            r5 = rd32(r10);
            /* 8c07c720  mov.l @(r0,r12),r3 */
            r3 = rd32(r0 + r12);
            /* 8c07c722  jsr @r3; 8c07c724  mov r12,r4 */
            r4 = r12;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r12;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            r0 = tc_call(r3, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        }
    }
    /* 8c07c726  mov.l @(0x8c07c760),r1 */
    /* 8c07c728  mov.l @(0x8c07c75c),r3 */
    /* 8c07c72a  mov.l r9,@r3 */
    wr32(0x8c0ad6c0u, r9);
    /* 8c07c72c  mov.l @r1,r2 */
    /* 8c07c72e  tst r2,r2 */
    /* 8c07c730  bt 0x8c07c73c */
    if (rd32(0x8c1128ccu) != 0) {
        /* 8c07c732  mov.l @(0x8c07c764),r2 */
        /* 8c07c734  jsr @r2; 8c07c736  mov.l @(12,r15),r4 */
        r4 = rd32(r15 + 12u);
        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        r0 = tc_call(0x8c07adb6u, &a);
        r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
        /* 8c07c738  mov.l @(0x8c07c760),r3 */
        /* 8c07c73a  mov.l r9,@r3 */
        wr32(0x8c1128ccu, r9);
    }
    /* 8c07c73c  mov.l @r10,r0 */
    r0 = rd32(r10);
    /* 8c07c73e  add #16,r15 */
    r15 += 16u;
    /* 8c07c740  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c07c742  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c07c744  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c07c746  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c07c748  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c07c74a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c07c74c  rts; 8c07c74e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
