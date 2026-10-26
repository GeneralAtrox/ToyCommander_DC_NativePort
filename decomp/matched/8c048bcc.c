#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
/* A denormal as the SH-4's FPU reads it (FPSCR.DN=1): a signed zero. */
static f32 f_dn(f32 x) { u32 u = f2u(x); return (u & 0x7f800000u) ? x : u2f(u & 0x80000000u); }

void fn_8c048bcc(s32 param_r4, u32 param_r5, s32 param_r6)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fl_ = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fl_; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9;
    /* 8c048bcc  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c048bce  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c048bd0  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c048bd2  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c048bd4  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c048bd6  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c048bd8  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c048bda  add #-76,r15 */
    r15 -= 76u;
    /* 8c048bdc  mov.w @(0x8c048c90),r0 */
    /* 8c048bde  mov.l r4,@(12,r15) */
    wr32(r15 + 12u, r4);
    /* 8c048be0  mov.l r5,@r15 */
    wr32(r15, r5);
    /* 8c048be2  mov.l r6,@(8,r15) */
    wr32(r15 + 8u, r6);
    /* 8c048be4  mov.l @r15,r3 */
    /* 8c048be6  mov.l @r3,r2 */
    /* 8c048be8  mov.l @(0x8c048ca0),r3 */
    /* 8c048bea  mov.l r2,@(16,r15) */
    wr32(r15 + 16u, rd32(rd32(r15)));
    /* 8c048bec  mov.l @r3,r5 */
    r5 = rd32(0x8c0c78a0u);
    /* 8c048bee  mov.l @(r0,r5),r4 */
    r4 = rd32(r5 + 0x14cu);
    /* 8c048bf0  add #4,r0 */
    /* 8c048bf2  mov.l @(r0,r5),r2 */
    r2 = rd32(r5 + 0x150u);
    /* 8c048bf4  tst r4,r4 */
    /* 8c048bf6  mov.l r2,@(24,r15) */
    wr32(r15 + 24u, r2);
    /* 8c048bf8  mov.l @(16,r15),r3 */
    /* 8c048bfa  add #-1,r3 */
    /* 8c048bfc  shll2 r3 */
    r3 = (rd32(r15 + 16u) - 1u) << 2;
    /* 8c048bfe  mov r2,r0 */
    /* 8c048c00  nop */
    /* 8c048c02  mov.l @(r0,r3),r3 */
    r3 = rd32(r2 + r3);
    /* 8c048c04  mov #0,r10 */
    r10 = 0x0u;
    /* 8c048c06  mov.l r3,@(20,r15) */
    wr32(r15 + 20u, r3);
    /* 8c048c08  mov.l @r15,r2 */
    /* 8c048c0a  mov.l @(8,r2),r3 */
    /* 8c048c0c  mov.l r3,@(4,r15) */
    wr32(r15 + 4u, rd32(rd32(r15) + 8u));
    for (;;) {
        /* 8c048c0e  mov r15,r4 */
        /* 8c048c10  add #4,r4 */
        r4 = r15 + 4u;
        /* 8c048c12  mov.l @(4,r15),r2 */
        r2 = rd32(r15 + 4u);
        /* 8c048c14  mov #-2,r5 */
        r5 = 0xfffffffeu;
        /* 8c048c16  mov.w @(0x8c048c92),r8 */
        r8 = 0x80u;
        /* 8c048c18  mov.l r2,@(16,r15) */
        wr32(r15 + 16u, r2);
        /* 8c048c1a  mov.l @r4,r3 */
        /* 8c048c1c  add #1,r3 */
        /* 8c048c1e  mov r3,r13 */
        /* 8c048c20  and r5,r13 */
        r13 = (rd32(r4) + 1u) & 0xfffffffeu;
        /* 8c048c22  mov.l r13,@r4 */
        wr32(r4, r13);
        /* 8c048c24  mov.l @r4,r2 */
        r2 = rd32(r4);
        /* 8c048c26  mov.w @r13,r13 */
        r13 = (u32)(s32)(s16)rd16(r13);
        /* 8c048c28  add #2,r2 */
        r2 += 2u;
        /* 8c048c2a  mov.l r2,@r4 */
        wr32(r4, r2);
        /* 8c048c2c  exts.w r13,r4 */
        r4 = (u32)(s32)(s16)r13;
        /* 8c048c2e  mov r4,r0 */
        r0 = r4;
        /* 8c048c30  nop */
        /* 8c048c32  mov.w @(0x8c048c94),r1 */
        /* 8c048c34  cmp/eq r1,r0 */
        t = r4 == 0x107u;
        /* 8c048c36  bt/s 0x8c048c5e; 8c048c38  mov #4,r13 */
        r13 = 0x4u;
        if (t) {
            /* 8c048c5e  mov.l @(4,r15),r3 */
            r3 = rd32(r15 + 4u);
            /* 8c048c60  mov #32,r4 */
            /* 8c048c62  mov.l @r15,r2 */
            r2 = rd32(r15);
            /* 8c048c64  add #-2,r3 */
            r3 -= 2u;
            /* 8c048c66  mov.l r3,@(8,r2) */
            wr32(r2 + 8u, r3);
            /* 8c048c68  mov.l @r15,r3 */
            r3 = rd32(r15);
            /* 8c048c6a  mov.l @(4,r3),r2 */
            /* 8c048c6c  or r4,r2 */
            r2 = rd32(r3 + 4u) | 0x20u;
            /* 8c048c6e  bra 0x8c048f8e; 8c048c70  mov.l r2,@(4,r3) */
            wr32(r3 + 4u, r2);
            fl_ = 1u;
            break;
        }
        /* 8c048c3a  mov.w @(0x8c048c96),r1 */
        /* 8c048c3c  cmp/eq r1,r0 */
        /* 8c048c3e  bt 0x8c048c72 */
        if (r0 == 0x108u) {
            /* 8c048c72  mov r15,r4 */
            r4 = r15;
            /* 8c048c74  bsr 0x8c048914; 8c048c76  add #4,r4 */
            r4 += 4u;
            sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = 0;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = 0;
            r0 = tc_call(0x8c048914u, &a);
            r10 = sh4_r(10); r13 = sh4_r(13);
            /* 8c048c78  mov.l @r15,r2 */
            /* 8c048c7a  mov r0,r4 */
            /* 8c048c7c  mov.l r4,@(12,r2) */
            wr32(rd32(r15) + 12u, r0);
            /* 8c048c7e  mov.l @r15,r3 */
            /* 8c048c80  mov.l @(4,r3),r2 */
            r2 = rd32(rd32(r15) + 4u);
            /* 8c048c82  tst r2,r13 */
            /* 8c048c84  bt 0x8c048c0e */
            if ((r13 & r2) != 0) {
                /* 8c048c86  mov.l @(4,r15),r3 */
                /* 8c048c88  mov.l @r15,r1 */
                /* 8c048c8a  mov.l r3,@(8,r1) */
                wr32(rd32(r15) + 8u, rd32(r15 + 4u));
                /* 8c048c8c  bra 0x8c048f8e; 8c048c8e  nop */
                fl_ = 1u;
                break;
            }
        } else {
            /* 8c048c40  mov.w @(0x8c048c98),r1 */
            /* 8c048c42  cmp/eq r1,r0 */
            /* 8c048c44  bt 0x8c048ca4 */
            if (r0 == 0x109u) {
                /* 8c048ca4  mov r15,r4 */
                r4 = r15;
                /* 8c048ca6  bsr 0x8c048914; 8c048ca8  add #4,r4 */
                r4 += 4u;
                sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                r0 = tc_call(0x8c048914u, &a);
                r13 = sh4_r(13);
                /* 8c048caa  mov.l @r15,r2 */
                r2 = rd32(r15);
                /* 8c048cac  mov r0,r12 */
                r12 = r0;
                /* 8c048cae  mov.l @(0x8c048dac),r11 */
                r11 = 0x8c018bd0u;
                /* 8c048cb0  mov.l @(16,r2),r3 */
                /* 8c048cb2  cmp/eq r12,r3 */
                /* 8c048cb4  bt 0x8c048cf2 */
                if (rd32(r2 + 16u) != r0) {
                    /* 8c048cb6  mov.l @r15,r1 */
                    /* 8c048cb8  mov.l r12,@(16,r1) */
                    wr32(rd32(r15) + 16u, r12);
                    /* 8c048cba  mov.l @r15,r3 */
                    /* 8c048cbc  mov.l @(4,r3),r2 */
                    r2 = rd32(rd32(r15) + 4u);
                    /* 8c048cbe  tst r13,r2 */
                    /* 8c048cc0  bf 0x8c048cf2 */
                    if ((r2 & r13) == 0) {
                        /* 8c048cc2  jsr @r11; 8c048cc4  mov r12,r4 */
                        r4 = r12;
                        sh4_set_r(11, r11); sh4_set_r(12, r12);
                        a.r[0] = r12;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = r7;
                        a.fr[0] = fr4;
                        r0 = tc_call(r11, &a);
                        r10 = sh4_r(10);
                        /* 8c048cc6  tst r10,r10 */
                        t = r10 == 0;
                        /* 8c048cc8  bf/s 0x8c048cd6; 8c048cca  mov r0,r9 */
                        r9 = r0;
                        if (t) {
                            /* 8c048ccc  mov.l @r15,r3 */
                            r3 = rd32(r15);
                            /* 8c048cce  mov.l @(8,r15),r2 */
                            r2 = rd32(r15 + 8u);
                            /* 8c048cd0  mov.l @(8,r15),r10 */
                            r10 = rd32(r15 + 8u);
                            /* 8c048cd2  mov.l r2,@(32,r3) */
                            wr32(r3 + 32u, r2);
                            /* 8c048cd4  add #36,r10 */
                            r10 += 36u;
                        }
                        /* 8c048cd6  mov.l @(0x8c048db0),r3 */
                        /* 8c048cd8  mov r9,r4 */
                        r4 = r9;
                        /* 8c048cda  jsr @r3; 8c048cdc  add #36,r4 */
                        r4 += 36u;
                        sh4_set_r(9, r9); sh4_set_r(10, r10);
                        a.r[0] = r4;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        r0 = tc_call(0x8c063588u, &a);
                        r10 = sh4_r(10);
                        /* 8c048cde  mov.l @(0x8c048db4),r2 */
                        /* 8c048ce0  jsr @r2; 8c048ce2  mov r10,r4 */
                        r4 = r10;
                        a.r[0] = r10;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        r0 = tc_call(0x8c063606u, &a);
                        /* 8c048ce4  mov.l @(0x8c048db8),r3 */
                        /* 8c048ce6  jsr @r3; 8c048ce8  nop */
                        a.r[0] = 0;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        r0 = tc_call(0x8c0636deu, &a);
                        /* 8c048cea  mov.l @r15,r4 */
                        r4 = rd32(r15);
                        /* 8c048cec  mov.l @(0x8c048dbc),r10 */
                        r10 = 0x8c0635b8u;
                        /* 8c048cee  jsr @r10; 8c048cf0  add #20,r4 */
                        r4 += 20u;
                        sh4_set_r(10, r10);
                        a.r[0] = r4;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        r0 = tc_call(0x8c0635b8u, &a);
                        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    }
                }
                /* 8c048cf2  mov.l @r15,r3 */
                /* 8c048cf4  mov.l @(4,r3),r2 */
                /* 8c048cf6  tst r2,r13 */
                t = (r13 & rd32(rd32(r15) + 4u)) == 0;
                /* 8c048cf8  bf/s 0x8c048d00; 8c048cfa  mov #-1,r9 */
                r9 = 0xffffffffu;
                if (!t) {
                    fl_ = 2u;
                    break;
                }
                /* 8c048cfc  bra 0x8c048e1c; 8c048cfe  nop */
                /* 8c048e1c  jsr @r11; 8c048e1e  mov r12,r4 */
                r4 = r12;
                sh4_set_r(9, r9); sh4_set_r(11, r11); sh4_set_r(12, r12);
                a.r[0] = r12;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = fr4;
                r0 = tc_call(r11, &a);
                /* 8c048e20  mov.l @(0x8c048ed0),r3 */
                /* 8c048e22  mov r0,r13 */
                r13 = r0;
                /* 8c048e24  mov.l @(8,r15),r4 */
                r4 = rd32(r15 + 8u);
                /* 8c048e26  jsr @r3; 8c048e28  add #36,r4 */
                r4 += 36u;
                sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                r0 = tc_call(0x8c063588u, &a);
                r13 = sh4_r(13);
                /* 8c048e2a  mov.l @(0x8c048ed4),r2 */
                /* 8c048e2c  mov r13,r4 */
                r4 = r13;
                /* 8c048e2e  jsr @r2; 8c048e30  add #36,r4 */
                r4 += 36u;
                a.r[0] = r4;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                r0 = tc_call(0x8c063606u, &a);
                /* 8c048e32  mov.l @(0x8c048ed8),r3 */
                /* 8c048e34  jsr @r3; 8c048e36  nop */
                a.r[0] = 0;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                r0 = tc_call(0x8c0636deu, &a);
                /* 8c048e38  mov.l @r15,r4 */
                r4 = rd32(r15);
                /* 8c048e3a  mov.l @(0x8c048edc),r12 */
                r12 = 0x8c061270u;
                /* 8c048e3c  jsr @r12; 8c048e3e  add #20,r4 */
                r4 += 20u;
                sh4_set_r(12, r12);
                a.r[0] = r4;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                r0 = tc_call(0x8c061270u, &a);
                fr0 = u2f(r0);
                r8 = sh4_r(8); r9 = sh4_r(9); r13 = sh4_r(13);
                /* 8c048e40  mova @(0x8c048ee0),r0 */
                /* 8c048e42  fmov.s @r0,fr3 */
                /* 8c048e44  fcmp/gt fr0,fr3 */
                /* 8c048e46  bf 0x8c048ebe */
                if (rdf32(0x8c048ee0u) > fr0) {
                    fl_ = 3u;
                    break;
                }
                /* 8c048ebe  mov.l @r15,r2 */
                r2 = rd32(r15);
                /* 8c048ec0  mov r13,r10 */
                r10 = r13;
                /* 8c048ec2  mov.l r13,@(32,r2) */
                wr32(r2 + 32u, r13);
                /* 8c048ec4  mov.l @r15,r3 */
                /* 8c048ec6  mov.l r9,@(16,r3) */
                wr32(rd32(r15) + 16u, r9);
                /* 8c048ec8  bra 0x8c048c0e; 8c048eca  add #36,r10 */
                r10 += 36u;
            } else {
                /* 8c048c46  mov.w @(0x8c048c9a),r1 */
                /* 8c048c48  cmp/eq r1,r0 */
                /* 8c048c4a  bf 0x8c048c50 */
                if (r0 != 0x10bu) {
                    /* 8c048c50  mov.w @(0x8c048c9c),r1 */
                    /* 8c048c52  cmp/eq r1,r0 */
                    /* 8c048c54  bf 0x8c048c5a */
                    if (r0 != 0x10au) {
                        /* 8c048c5a  bra 0x8c048c0e; 8c048c5c  nop */
                    } else {
                        /* 8c048c56  bra 0x8c048f7e; 8c048c58  nop */
                        /* 8c048f7e  mov r15,r4 */
                        r4 = r15;
                        /* 8c048f80  bsr 0x8c048914; 8c048f82  add #4,r4 */
                        r4 += 4u;
                        sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(13, r13);
                        a.r[0] = r4;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        r0 = tc_call(0x8c048914u, &a);
                        r10 = sh4_r(10);
                        /* 8c048f84  mov.l @(20,r15),r3 */
                        /* 8c048f86  mov r0,r4 */
                        /* 8c048f88  add r3,r4 */
                        r4 = r0 + rd32(r15 + 20u);
                        /* 8c048f8a  bra 0x8c048c0e; 8c048f8c  mov.l r4,@(4,r15) */
                        wr32(r15 + 4u, r4);
                    }
                } else {
                    /* 8c048c4c  bra 0x8c048ee8; 8c048c4e  nop */
                    /* 8c048ee8  mov r15,r4 */
                    r4 = r15;
                    /* 8c048eea  bsr 0x8c0489a8; 8c048eec  add #4,r4 */
                    r4 += 4u;
                    sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    r0 = tc_call(0x8c0489a8u, &a);
                    fr0 = u2f(r0);
                    r8 = sh4_r(8); r10 = sh4_r(10); r13 = sh4_r(13);
                    /* 8c048eee  mov.l @(12,r15),r3 */
                    r3 = rd32(r15 + 12u);
                    /* 8c048ef0  mov #100,r0 */
                    /* 8c048ef2  fmov fr0,fr4 */
                    fr4 = fr0;
                    /* 8c048ef4  mov.l @(r0,r3),r2 */
                    r2 = rd32(r3 + 0x64u);
                    /* 8c048ef6  fldi0 fr6 */
                    fr6 = 0.0f;
                    /* 8c048ef8  tst r2,r8 */
                    t = (r8 & r2) == 0;
                    /* 8c048efa  bt/s 0x8c048f52; 8c048efc  fldi1 fr5 */
                    fr5 = 1.0f;
                    if (t) {
                        /* 8c048f52  mov.l @r15,r2 */
                        /* 8c048f54  mov.l @(4,r2),r3 */
                        r3 = rd32(rd32(r15) + 4u);
                        /* 8c048f56  tst r3,r13 */
                        /* 8c048f58  bf 0x8c048f5e */
                        if ((r13 & r3) != 0) {
                            /* 8c048f5e  fcmp/gt fr5,fr4 */
                            /* 8c048f60  bf 0x8c048f66 */
                            if (!(fr4 > fr5)) {
                                /* 8c048f66  fldi0 fr3 */
                                /* 8c048f68  fcmp/gt fr4,fr3 */
                                /* 8c048f6a  bf 0x8c048f6e */
                                if ((0.0f) > fr4) {
                                    /* 8c048f6c  fmov fr6,fr4 */
                                    fr4 = fr6;
                                }
                            } else {
                                /* 8c048f62  bra 0x8c048f6e; 8c048f64  fmov fr5,fr4 */
                                fr4 = fr5;
                            }
                            /* 8c048f6e  mov.l @r15,r2 */
                            r2 = rd32(r15);
                            /* 8c048f70  mov #36,r0 */
                            /* 8c048f72  mov r2,r3 */
                            /* 8c048f74  fmov.s @(r0,r3),fr3 */
                            fr3 = rdf32(r2 + 0x24u);
                            /* 8c048f76  mov #40,r0 */
                            r0 = 0x28u;
                            /* 8c048f78  fmul fr4,fr3 */
                            fr3 = f_dn(fr3) * fr4;
                            /* 8c048f7a  bra 0x8c048c0e; 8c048f7c  fmov.s fr3,@(r0,r2) */
                            wrf32(r0 + r2, fr3);
                        } else {
                            /* 8c048f5a  bra 0x8c048c0e; 8c048f5c  nop */
                        }
                    } else {
                        /* 8c048efe  fcmp/gt fr5,fr4 */
                        t = fr4 > fr5;
                        /* 8c048f00  mov.w @(0x8c048fa0),r0 */
                        /* 8c048f02  mov.l @(12,r15),r13 */
                        r13 = rd32(r15 + 12u);
                        /* 8c048f04  mov.w @(0x8c048fa2),r4 */
                        r4 = 0x174u;
                        /* 8c048f06  mov.l @(r0,r13),r13 */
                        r13 = rd32(r13 + 0x10cu);
                        /* 8c048f08  bf/s 0x8c048f0e; 8c048f0a  add r13,r4 */
                        r4 += r13;
                        if (t) {
                            /* 8c048f0c  fmov fr5,fr4 */
                            fr4 = fr5;
                        }
                        /* 8c048f0e  mov.w @(0x8c048fa4),r1 */
                        /* 8c048f10  mov.l @(12,r15),r0 */
                        r0 = rd32(r15 + 12u);
                        /* 8c048f12  fldi1 fr5 */
                        fr5 = 1.0f;
                        /* 8c048f14  mov.l @(r0,r1),r0 */
                        /* 8c048f16  mov.l @r0,r0 */
                        r0 = rd32(rd32(r0 + 0x100u));
                        /* 8c048f18  cmp/eq #10,r0 */
                        t = r0 == 0xau;
                        /* 8c048f1a  bt/s 0x8c048f2a; 8c048f1c  fneg fr5 */
                        fr5 = -fr5;
                        if (t) {
                            /* 8c048f2a  fcmp/gt fr4,fr5 */
                            /* 8c048f2c  bf 0x8c048f42 */
                            if (fr5 > fr4) {
                                /* 8c048f2e  bra 0x8c048f42; 8c048f30  fmov fr5,fr4 */
                                fr4 = fr5;
                            }
                        } else {
                            /* 8c048f1e  cmp/eq #11,r0 */
                            /* 8c048f20  bt 0x8c048f32 */
                            if (r0 == 0xbu) {
                                /* 8c048f32  fldi0 fr3 */
                                /* 8c048f34  fcmp/gt fr4,fr3 */
                                /* 8c048f36  bf 0x8c048f42 */
                                if ((0.0f) > fr4) {
                                    /* 8c048f38  bra 0x8c048f42; 8c048f3a  fmov fr6,fr4 */
                                    fr4 = fr6;
                                }
                            } else {
                                /* 8c048f22  cmp/eq #12,r0 */
                                /* 8c048f24  bt 0x8c048f3c */
                                if (r0 == 0xcu) {
                                    /* 8c048f3c  fcmp/gt fr4,fr5 */
                                    /* 8c048f3e  bf 0x8c048f42 */
                                    if (fr5 > fr4) {
                                        /* 8c048f40  fmov fr5,fr4 */
                                        fr4 = fr5;
                                    }
                                } else {
                                    /* 8c048f26  bra 0x8c048f42; 8c048f28  nop */
                                }
                            }
                        }
                        /* 8c048f42  mov.w @(0x8c048fa6),r0 */
                        r0 = 0x168u;
                        /* 8c048f44  mov.l @(0x8c048fa8),r12 */
                        r12 = 0x8c0147acu;
                        /* 8c048f46  fmov.s fr4,@(r0,r13) */
                        wrf32(r0 + r13, fr4);
                        /* 8c048f48  add #4,r0 */
                        r0 = 0x16cu;
                        /* 8c048f4a  jsr @r12; 8c048f4c  mov.l @(r0,r13),r5 */
                        r5 = rd32(r0 + r13);
                        sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = fr4;
                        r0 = tc_call(0x8c0147acu, &a);
                        r10 = sh4_r(10);
                        /* 8c048f4e  bra 0x8c048c0e; 8c048f50  nop */
                    }
                }
            }
        }
    }
    do {
        if (fl_ != 3u) {
            if (fl_ == 2u) {
                fl_ = 0u;
            } else if (fl_ == 1u) {
                fl_ = 0u;
                break;
            }
            /* 8c048d00  mov.l @r15,r4 */
            r4 = rd32(r15);
            /* 8c048d02  mov #4,r1 */
            /* 8c048d04  mov.l @(0x8c048dc0),r5 */
            r5 = 0x8c0a76ccu;
            /* 8c048d06  mov #8,r0 */
            r0 = 0x8u;
            /* 8c048d08  add #36,r4 */
            r4 += 36u;
            /* 8c048d0a  add r4,r1 */
            /* 8c048d0c  fmov.s @(r0,r4),fr2 */
            /* 8c048d0e  fmov.s @r1,fr3 */
            /* 8c048d10  fmov.s @r5,fr0 */
            /* 8c048d12  fmac fr0,fr3,fr2 */
            fr2 = sh4_fmac(rdf32(0x8c0a76ccu), rdf32((r4 + 0x4u)), rdf32(r4 + 0x8u));
            /* 8c048d14  fmov.s fr2,@(r0,r4) */
            wrf32(r0 + r4, fr2);
            /* 8c048d16  mov #48,r0 */
            /* 8c048d18  mov.l @r15,r2 */
            r2 = rd32(r15);
            /* 8c048d1a  fmov fr2,fr4 */
            fr4 = fr2;
            /* 8c048d1c  fmov.s @(r0,r2),fr3 */
            /* 8c048d1e  fcmp/gt fr4,fr3 */
            /* 8c048d20  bt 0x8c048e12 */
            if (rdf32(r2 + 0x30u) > fr4) {
                /* 8c048e12  mov.l @(16,r15),r3 */
                /* 8c048e14  mov.l @r15,r1 */
                /* 8c048e16  mov.l r3,@(8,r1) */
                wr32(rd32(r15) + 8u, rd32(r15 + 16u));
                /* 8c048e18  bra 0x8c048f8e; 8c048e1a  nop */
                break;
            }
            /* 8c048d22  mov.l @r15,r10 */
            r10 = rd32(r15);
            /* 8c048d24  mov #48,r1 */
            /* 8c048d26  mov #44,r0 */
            r0 = 0x2cu;
            /* 8c048d28  mov.l @(4,r15),r13 */
            r13 = rd32(r15 + 4u);
            /* 8c048d2a  add r10,r1 */
            /* 8c048d2c  fmov.s @(r0,r10),fr2 */
            /* 8c048d2e  fmov.s @r1,fr3 */
            /* 8c048d30  fsub fr3,fr2 */
            fr2 = rdf32(r10 + 0x2cu) - rdf32((r10 + 0x30u));
            /* 8c048d32  fmov.s fr2,@(r0,r10) */
            wrf32(r0 + r10, fr2);
            /* 8c048d34  jsr @r11; 8c048d36  mov r12,r4 */
            r4 = r12;
            sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r12;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            r0 = tc_call(r11, &a);
            r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13);
            /* 8c048d38  mov r13,r6 */
            /* 8c048d3a  mov r0,r4 */
            /* 8c048d3c  mov r15,r4 */
            r4 = r15;
            /* 8c048d3e  mov.l r0,@(32,r10) */
            wr32(r10 + 32u, r0);
            /* 8c048d40  mov.l r9,@(16,r10) */
            wr32(r10 + 16u, r9);
            /* 8c048d42  mov.l @r10,r5 */
            r5 = rd32(r10);
            /* 8c048d44  bsr 0x8c048ad8; 8c048d46  add #28,r4 */
            r4 += 28u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r13;
            a.r[3] = 0;
            a.fr[0] = 0;
            r0 = tc_call(0x8c048ad8u, &a);
            /* 8c048d48  mov.l @(0x8c048dc4),r13 */
            r13 = 0x8c042c30u;
            /* 8c048d4a  mov r0,r6 */
            r6 = r0;
            /* 8c048d4c  tst r6,r6 */
            /* 8c048d4e  bt 0x8c048dc8 */
            if (r0 == 0) {
                /* 8c048dc8  mov.w @(0x8c048ecc),r3 */
                /* 8c048dca  mov r15,r2 */
                /* 8c048dcc  mov.l @r15,r12 */
                r12 = rd32(r15);
                /* 8c048dce  add #28,r2 */
                r2 = r15 + 28u;
                /* 8c048dd0  mov r15,r5 */
                /* 8c048dd2  add #28,r5 */
                r5 = r15 + 28u;
                /* 8c048dd4  add r12,r3 */
                r3 = 0x108u + r12;
                /* 8c048dd6  mov r12,r4 */
                r4 = r12;
                /* 8c048dd8  mov.l @r3,r1 */
                r1 = rd32(r3);
                /* 8c048dda  mov.l @(4,r3),r0 */
                r0 = rd32(r3 + 4u);
                /* 8c048ddc  mov.l r1,@r2 */
                wr32(r2, r1);
                /* 8c048dde  mov.l r0,@(4,r2) */
                wr32(r2 + 4u, r0);
                /* 8c048de0  mov.l @(12,r3),r0 */
                r0 = rd32(r3 + 12u);
                /* 8c048de2  mov.l @(8,r3),r1 */
                /* 8c048de4  mov.l r1,@(8,r2) */
                wr32(r2 + 8u, rd32(r3 + 8u));
                /* 8c048de6  mov.l r0,@(12,r2) */
                wr32(r2 + 12u, r0);
                /* 8c048de8  mov.l @(20,r3),r0 */
                r0 = rd32(r3 + 20u);
                /* 8c048dea  mov.l @(16,r3),r1 */
                /* 8c048dec  mov.l r1,@(16,r2) */
                wr32(r2 + 16u, rd32(r3 + 16u));
                /* 8c048dee  mov.l r0,@(20,r2) */
                wr32(r2 + 20u, r0);
                /* 8c048df0  mov.l @(28,r3),r0 */
                r0 = rd32(r3 + 28u);
                /* 8c048df2  mov.l @(24,r3),r1 */
                /* 8c048df4  mov.l r1,@(24,r2) */
                wr32(r2 + 24u, rd32(r3 + 24u));
                /* 8c048df6  mov.l r0,@(28,r2) */
                wr32(r2 + 28u, r0);
                /* 8c048df8  mov.l @(36,r3),r0 */
                r0 = rd32(r3 + 36u);
                /* 8c048dfa  mov.l @(32,r3),r1 */
                /* 8c048dfc  mov.l r1,@(32,r2) */
                wr32(r2 + 32u, rd32(r3 + 32u));
                /* 8c048dfe  mov.l r0,@(36,r2) */
                wr32(r2 + 36u, r0);
                /* 8c048e00  mov.l @(44,r3),r0 */
                r0 = rd32(r3 + 44u);
                /* 8c048e02  mov.l @(40,r3),r1 */
                /* 8c048e04  mov.l r1,@(40,r2) */
                wr32(r2 + 40u, rd32(r3 + 40u));
                /* 8c048e06  mov.l r0,@(44,r2) */
                wr32(r2 + 44u, r0);
                /* 8c048e08  jsr @r13; 8c048e0a  add #36,r4 */
                r4 += 36u;
                sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = fr4;
                r0 = tc_call(r13, &a);
                r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c048e0c  mov.l @(4,r15),r3 */
                r3 = rd32(r15 + 4u);
                /* 8c048e0e  bra 0x8c048f8e; 8c048e10  mov.l r3,@(8,r12) */
                wr32(r12 + 8u, r3);
                break;
            }
            /* 8c048d50  mov.l @r15,r5 */
            r5 = rd32(r15);
            /* 8c048d52  mov r15,r4 */
            r4 = r15;
            /* 8c048d54  mov.l @r5,r5 */
            r5 = rd32(r5);
            /* 8c048d56  bsr 0x8c048ad8; 8c048d58  add #28,r4 */
            r4 += 28u;
            sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = 0;
            a.fr[0] = 0;
            r0 = tc_call(0x8c048ad8u, &a);
            r13 = sh4_r(13);
            /* 8c048d5a  mov r0,r4 */
            /* 8c048d5c  tst r4,r4 */
            /* 8c048d5e  bf 0x8c048d9a */
            if (r0 == 0) {
                /* 8c048d60  mov.w @(0x8c048daa),r2 */
                /* 8c048d62  mov.l @r15,r3 */
                /* 8c048d64  add r2,r3 */
                r3 = rd32(r15) + 0x108u;
                /* 8c048d66  mov r15,r2 */
                /* 8c048d68  mov.l @r3,r1 */
                r1 = rd32(r3);
                /* 8c048d6a  add #28,r2 */
                r2 = r15 + 28u;
                /* 8c048d6c  mov.l @(4,r3),r0 */
                r0 = rd32(r3 + 4u);
                /* 8c048d6e  mov.l r1,@r2 */
                wr32(r2, r1);
                /* 8c048d70  mov.l r0,@(4,r2) */
                wr32(r2 + 4u, r0);
                /* 8c048d72  mov.l @(12,r3),r0 */
                r0 = rd32(r3 + 12u);
                /* 8c048d74  mov.l @(8,r3),r1 */
                /* 8c048d76  mov.l r1,@(8,r2) */
                wr32(r2 + 8u, rd32(r3 + 8u));
                /* 8c048d78  mov.l r0,@(12,r2) */
                wr32(r2 + 12u, r0);
                /* 8c048d7a  mov.l @(20,r3),r0 */
                r0 = rd32(r3 + 20u);
                /* 8c048d7c  mov.l @(16,r3),r1 */
                /* 8c048d7e  mov.l r1,@(16,r2) */
                wr32(r2 + 16u, rd32(r3 + 16u));
                /* 8c048d80  mov.l r0,@(20,r2) */
                wr32(r2 + 20u, r0);
                /* 8c048d82  mov.l @(28,r3),r0 */
                r0 = rd32(r3 + 28u);
                /* 8c048d84  mov.l @(24,r3),r1 */
                /* 8c048d86  mov.l r1,@(24,r2) */
                wr32(r2 + 24u, rd32(r3 + 24u));
                /* 8c048d88  mov.l r0,@(28,r2) */
                wr32(r2 + 28u, r0);
                /* 8c048d8a  mov.l @(36,r3),r0 */
                r0 = rd32(r3 + 36u);
                /* 8c048d8c  mov.l @(32,r3),r1 */
                /* 8c048d8e  mov.l r1,@(32,r2) */
                wr32(r2 + 32u, rd32(r3 + 32u));
                /* 8c048d90  mov.l r0,@(36,r2) */
                wr32(r2 + 36u, r0);
                /* 8c048d92  mov.l @(44,r3),r0 */
                r0 = rd32(r3 + 44u);
                /* 8c048d94  mov.l @(40,r3),r1 */
                /* 8c048d96  mov.l r1,@(40,r2) */
                wr32(r2 + 40u, rd32(r3 + 40u));
                /* 8c048d98  mov.l r0,@(44,r2) */
                wr32(r2 + 44u, r0);
            }
            /* 8c048d9a  mov.l @r15,r4 */
            r4 = rd32(r15);
            /* 8c048d9c  mov r15,r5 */
            /* 8c048d9e  add #28,r5 */
            r5 = r15 + 28u;
            /* 8c048da0  jsr @r13; 8c048da2  add #36,r4 */
            r4 += 36u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            r0 = tc_call(r13, &a);
            r13 = sh4_r(13);
            /* 8c048da4  mov.l @r15,r3 */
            r3 = rd32(r15);
            /* 8c048da6  bra 0x8c048eba; 8c048da8  mov.l @(4,r15),r2 */
            r2 = rd32(r15 + 4u);
            /* 8c048eba  bra 0x8c048f8e; 8c048ebc  mov.l r2,@(8,r3) */
            wr32(r3 + 8u, r2);
            break;
        }
        fl_ = 0u;
        /* 8c048e48  mov.l @(12,r15),r2 */
        /* 8c048e4a  mov #100,r0 */
        /* 8c048e4c  mov.l @(r0,r2),r3 */
        r3 = rd32(rd32(r15 + 12u) + 0x64u);
        /* 8c048e4e  tst r3,r8 */
        /* 8c048e50  bt 0x8c048eb6 */
        if ((r8 & r3) != 0) {
            /* 8c048e52  mov.l @r15,r3 */
            /* 8c048e54  mov #2,r4 */
            /* 8c048e56  mov.l @(4,r3),r2 */
            r2 = rd32(rd32(r15) + 4u);
            /* 8c048e58  tst r4,r2 */
            /* 8c048e5a  bt 0x8c048e62 */
            if ((r2 & 0x2u) == 0) {
                /* 8c048e62  mov #0,r7 */
                r7 = 0x0u;
            } else {
                /* 8c048e5c  mov #1,r4 */
                r4 = 0x1u;
                /* 8c048e5e  bra 0x8c048e64; 8c048e60  mov r4,r7 */
                r7 = r4;
            }
            /* 8c048e64  mov.l @(8,r15),r6 */
            r6 = rd32(r15 + 8u);
            /* 8c048e66  mov r13,r4 */
            /* 8c048e68  add #36,r4 */
            r4 = r13 + 36u;
            /* 8c048e6a  mov r15,r13 */
            /* 8c048e6c  add #36,r6 */
            r6 += 36u;
            /* 8c048e6e  fmov.s @r4+,fr9 */
            fr9 = rdf32(r4);
            r4 += 4u;
            /* 8c048e70  fmov.s @r6+,fr7 */
            fr7 = rdf32(r6);
            r6 += 4u;
            /* 8c048e72  add #64,r13 */
            r13 = r15 + 64u;
            /* 8c048e74  fmov.s @r4+,fr8 */
            fr8 = rdf32(r4);
            r4 += 4u;
            /* 8c048e76  mov r13,r5 */
            /* 8c048e78  fmov.s @r6+,fr6 */
            fr6 = rdf32(r6);
            r6 += 4u;
            /* 8c048e7a  add #8,r5 */
            r5 = r13 + 8u;
            /* 8c048e7c  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c048e7e  mov #32,r0 */
            /* 8c048e80  fmov.s @r6,fr4 */
            fr4 = rdf32(r6);
            /* 8c048e82  fsub fr6,fr8 */
            fr8 = fr8 - fr6;
            /* 8c048e84  fsub fr7,fr9 */
            fr9 = fr9 - fr7;
            /* 8c048e86  fsub fr4,fr5 */
            fr5 = fr5 - fr4;
            /* 8c048e88  fmov.s fr5,@r5 */
            wrf32(r5, fr5);
            /* 8c048e8a  fmov.s fr8,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr8);
            /* 8c048e8c  mov r15,r5 */
            /* 8c048e8e  add #52,r5 */
            r5 = r15 + 52u;
            /* 8c048e90  fmov.s fr9,@r13 */
            wrf32(r13, fr9);
            /* 8c048e92  mov.l @(8,r15),r6 */
            r6 = rd32(r15 + 8u);
            /* 8c048e94  mov r5,r4 */
            /* 8c048e96  add #8,r4 */
            r4 = r5 + 8u;
            /* 8c048e98  fmov.s @(r0,r6),fr4 */
            fr4 = rdf32(r6 + 0x20u);
            /* 8c048e9a  mov #20,r0 */
            /* 8c048e9c  fmov.s @(r0,r6),fr5 */
            fr5 = rdf32(r6 + 0x14u);
            /* 8c048e9e  mov #8,r0 */
            /* 8c048ea0  fmov.s @(r0,r6),fr6 */
            fr6 = rdf32(r6 + 0x8u);
            /* 8c048ea2  fmov.s fr4,@r4 */
            wrf32(r4, fr4);
            /* 8c048ea4  mov r15,r6 */
            /* 8c048ea6  mov.l @(0x8c048ee4),r13 */
            r13 = 0x8c035af0u;
            /* 8c048ea8  fmov.s fr5,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr5);
            /* 8c048eaa  add #64,r6 */
            r6 = r15 + 64u;
            /* 8c048eac  fmov.s fr6,@r5 */
            wrf32(r5, fr6);
            /* 8c048eae  mov r15,r5 */
            /* 8c048eb0  add #52,r5 */
            r5 = r15 + 52u;
            /* 8c048eb2  jsr @r13; 8c048eb4  mov.l @(12,r15),r4 */
            r4 = rd32(r15 + 12u);
            sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            r0 = tc_call(0x8c035af0u, &a);
            r13 = sh4_r(13);
        }
        /* 8c048eb6  mov.l @(16,r15),r2 */
        r2 = rd32(r15 + 16u);
        /* 8c048eb8  mov.l @r15,r3 */
        r3 = rd32(r15);
        /* 8c048eba  bra 0x8c048f8e; 8c048ebc  mov.l r2,@(8,r3) */
        wr32(r3 + 8u, r2);
    } while (0);
    /* 8c048f8e  add #76,r15 */
    r15 += 76u;
    /* 8c048f90  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c048f92  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c048f94  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c048f96  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c048f98  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c048f9a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c048f9c  rts; 8c048f9e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
