#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c0192e0(f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fpul; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9;
    /* 8c0192e0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0192e2  mov.l @(0x8c019350),r3 */
    /* 8c0192e4  jsr @r3; 8c0192e6  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    r0 = tc_call(0x8c044ab0u, &a);
    /* 8c0192e8  mov.l @(0x8c019354),r2 */
    /* 8c0192ea  jsr @r2; 8c0192ec  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    r0 = tc_call(0x8c03832au, &a);
    /* 8c0192ee  mov.l @(0x8c019358),r3 */
    /* 8c0192f0  jsr @r3; 8c0192f2  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    r0 = tc_call(0x8c038542u, &a);
    /* 8c0192f4  mov.l @(0x8c01935c),r2 */
    /* 8c0192f6  jsr @r2; 8c0192f8  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    r0 = tc_call(0x8c025cdeu, &a);
    /* 8c0192fa  mov.l @(0x8c019360),r3 */
    /* 8c0192fc  mov.l @r3,r0 */
    /* 8c0192fe  tst #0x10,r0 */
    /* 8c019300  bt 0x8c01930e */
    if ((rd32(0x8c0a4110u) & 0x10u) == 0) {
        /* 8c01930e  mov.l @(0x8c019368),r1 */
        /* 8c019310  mov.l @(0x8c01936c),r2 */
        r2 = 0x8c0a76c4u;
        /* 8c019312  jsr @r1; 8c019314  mov.l @r2,r4 */
        r4 = rd32(r2);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        r0 = tc_call(0x8c064e48u, &a);
        r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    } else {
        /* 8c019302  mov.l @(0x8c019368),r2 */
        /* 8c019304  mov.l @(0x8c019364),r1 */
        r1 = 0x8c0a4124u;
        /* 8c019306  jsr @r2; 8c019308  mov.l @r1,r4 */
        r4 = rd32(r1);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        r0 = tc_call(0x8c064e48u, &a);
        r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c01930a  bra 0x8c019316; 8c01930c  nop */
    }
    /* 8c019316  mov.l @(0x8c019370),r2 */
    /* 8c019318  mov #0,r3 */
    /* 8c01931a  mov.l @(0x8c019374),r1 */
    r1 = 0x8c0fc3acu;
    /* 8c01931c  mov.l r3,@r2 */
    wr32(0x8c0fc3a8u, 0x0u);
    /* 8c01931e  mov.l @(0x8c019378),r3 */
    /* 8c019320  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c019322  fmov.s fr3,@r1 */
    wrf32(r1, fr3);
    /* 8c019324  jmp @r3; 8c019326  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0189d0  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0189d2  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0189d4  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c0189d6  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c0189d8  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c0189da  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0189dc  add #-100,r15 */
    r15 -= 100u;
    /* 8c0189de  mov.l @(0x8c018a28),r2 */
    /* 8c0189e0  mov.w @(0x8c018a00),r0 */
    /* 8c0189e2  mov.l @r2,r3 */
    /* 8c0189e4  mov.l @(r0,r3),r1 */
    r1 = rd32(rd32(0x8c0c78a0u) + 0x128u);
    /* 8c0189e6  tst r1,r1 */
    /* 8c0189e8  bf 0x8c0189ee */
    if (r1 != 0) {
        /* 8c0189ee  mov.l @(0x8c018a30),r3 */
        /* 8c0189f0  mov.l @(0x8c018a2c),r4 */
        /* 8c0189f2  jsr @r3; 8c0189f4  nop */
        a.r[0] = 0x8c0fc4dcu;
        a.r[1] = 0;
        a.r[2] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        r0 = tc_call(0x8c0553fcu, &a);
        r9 = sh4_r(9);
        /* 8c0189f6  mov.w @(0x8c018a02),r0 */
        r0 = 0x11cu;
        /* 8c0189f8  mov.l @(0x8c018a28),r3 */
        r3 = 0x8c0c78a0u;
        /* 8c0189fa  bra 0x8c018b7a; 8c0189fc  mov.l @r3,r11 */
        r11 = rd32(r3);
        for (;;) {
            /* 8c018b7a  mov.l @(r0,r11),r11 */
            r11 = rd32(r0 + r11);
            /* 8c018b7c  tst r11,r11 */
            /* 8c018b7e  bt 0x8c018b84 */
            if (r11 == 0) break;
            /* 8c018b80  bra 0x8c018a34; 8c018b82  nop */
            /* 8c018a34  mov.l @r11,r3 */
            r3 = rd32(r11);
            /* 8c018a36  mov #6,r10 */
            r10 = 0x6u;
            /* 8c018a38  tst r10,r3 */
            /* 8c018a3a  bf 0x8c018a40 */
            if ((r3 & 0x6u) != 0) {
                /* 8c018a40  mov.l @r11,r3 */
                r3 = rd32(r11);
                /* 8c018a42  mov #-3,r4 */
                /* 8c018a44  mov.l @(0x8c018b94),r13 */
                r13 = 0x8c0393f2u;
                /* 8c018a46  and r4,r3 */
                r3 &= 0xfffffffdu;
                /* 8c018a48  mov r3,r2 */
                /* 8c018a4a  mov #4,r4 */
                r4 = 0x4u;
                /* 8c018a4c  or r4,r2 */
                /* 8c018a4e  mov.l r2,@r11 */
                wr32(r11, (r3 | 0x4u));
                /* 8c018a50  mov.l @(16,r11),r5 */
                r5 = rd32(r11 + 16u);
                /* 8c018a52  jsr @r13; 8c018a54  mov.l @(12,r11),r4 */
                r4 = rd32(r11 + 12u);
                sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                r0 = tc_call(0x8c0393f2u, &a);
                r11 = sh4_r(11);
                /* 8c018a56  mov r0,r9 */
                r9 = r0;
                /* 8c018a58  tst r9,r9 */
                /* 8c018a5a  bf 0x8c018a60 */
                if (r0 != 0) {
                    /* 8c018a60  mov.l @(0x8c018b98),r13 */
                    r13 = 0x8c061378u;
                    /* 8c018a62  mov r11,r5 */
                    /* 8c018a64  mov r11,r4 */
                    r4 = r11;
                    /* 8c018a66  add #68,r5 */
                    r5 = r11 + 68u;
                    /* 8c018a68  jsr @r13; 8c018a6a  add #80,r4 */
                    r4 += 80u;
                    sh4_set_r(9, r9); sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    r0 = tc_call(0x8c061378u, &a);
                    fr0 = u2f(r0);
                    /* 8c018a6c  fsqrt fr0 */
                    fr0 = sh4_fsqrt_rm(fr0);
                    /* 8c018a6e  mova @(0x8c018b9c),r0 */
                    /* 8c018a70  fmov fr0,fr4 */
                    fr4 = fr0;
                    /* 8c018a72  fmov.s fr4,@r15 */
                    wrf32(r15, fr4);
                    /* 8c018a74  fmov.s @r15,fr3 */
                    fr3 = rdf32(r15);
                    /* 8c018a76  fmov.s @r0,fr4 */
                    /* 8c018a78  fcmp/gt fr4,fr3 */
                    /* 8c018a7a  bf 0x8c018af2 */
                    if (fr3 > rdf32(0x8c018b9cu)) {
                        /* 8c018a7c  mova @(0x8c018ba0),r0 */
                        /* 8c018a7e  mov.l @(0x8c018ba4),r12 */
                        r12 = 0x8c04f16cu;
                        /* 8c018a80  fmov.s @r0,fr4 */
                        fr4 = rdf32(0x8c018ba0u);
                        /* 8c018a82  mov #8,r0 */
                        r0 = 0x8u;
                        /* 8c018a84  mov.l @(0x8c018ba8),r13 */
                        r13 = 0x8c068220u;
                        /* 8c018a86  fmul fr4,fr3 */
                        fr3 = fr3 * fr4;
                        /* 8c018a88  fmov.s fr3,@(r0,r15) */
                        wrf32(r0 + r15, fr3);
                        /* 8c018a8a  fmov.s @r15,fr2 */
                        /* 8c018a8c  fsub fr3,fr2 */
                        fr2 = rdf32(r15) - fr3;
                        /* 8c018a8e  jsr @r13; 8c018a90  fmov.s fr2,@r15 */
                        wrf32(r15, fr2);
                        sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = 0;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.fr[2] = 0;
                        a.fr[3] = 0;
                        r0 = tc_call(0x8c068220u, &a);
                        r12 = sh4_r(12);
                        /* 8c018a92  lds r0,fpul */
                        fpul = r0;
                        /* 8c018a94  mova @(0x8c018bac),r0 */
                        /* 8c018a96  fmov.s @r0,fr2 */
                        fr2 = rdf32(0x8c018bacu);
                        /* 8c018a98  mova @(0x8c018bb0),r0 */
                        /* 8c018a9a  fmov.s @r15,fr5 */
                        fr5 = rdf32(r15);
                        /* 8c018a9c  float fpul,fr3 */
                        fr3 = (f32)(s32)fpul;
                        /* 8c018a9e  fmov.s @r0,fr6 */
                        fr6 = rdf32(0x8c018bb0u);
                        /* 8c018aa0  fmov fr3,fr7 */
                        /* 8c018aa2  fmul fr2,fr7 */
                        fr7 = fr3 * fr2;
                        /* 8c018aa4  jsr @r12; 8c018aa6  fldi0 fr4 */
                        fr4 = 0.0f;
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        a.fr[2] = fr6;
                        a.fr[3] = fr7;
                        r0 = tc_call(r12, &a);
                        fr0 = u2f(r0);
                        r11 = sh4_r(11);
                        /* 8c018aa8  mov #4,r0 */
                        r0 = 0x4u;
                        /* 8c018aaa  mov r15,r5 */
                        /* 8c018aac  fmov.s fr0,@(r0,r15) */
                        wrf32(r0 + r15, fr0);
                        /* 8c018aae  mov #52,r0 */
                        /* 8c018ab0  fmov.s @(r0,r11),fr6 */
                        fr6 = rdf32(r11 + 0x34u);
                        /* 8c018ab2  mov #40,r0 */
                        /* 8c018ab4  fmov.s @(r0,r11),fr5 */
                        fr5 = rdf32(r11 + 0x28u);
                        /* 8c018ab6  add #12,r5 */
                        r5 = r15 + 12u;
                        /* 8c018ab8  mov #28,r0 */
                        /* 8c018aba  mov r5,r4 */
                        /* 8c018abc  fmov.s @(r0,r11),fr4 */
                        fr4 = rdf32(r11 + 0x1cu);
                        /* 8c018abe  add #8,r4 */
                        r4 = r5 + 8u;
                        /* 8c018ac0  mov r11,r6 */
                        /* 8c018ac2  fmov.s fr6,@r4 */
                        wrf32(r4, fr6);
                        /* 8c018ac4  add #68,r6 */
                        r6 = r11 + 68u;
                        /* 8c018ac6  fmov.s fr5,@-r4 */
                        r4 -= 4u;
                        wrf32(r4, fr5);
                        /* 8c018ac8  fmov.s fr4,@r5 */
                        wrf32(r5, fr4);
                        /* 8c018aca  mov r15,r5 */
                        /* 8c018acc  mov r6,r4 */
                        /* 8c018ace  add #12,r5 */
                        r5 = r15 + 12u;
                        /* 8c018ad0  fmov.s @r5+,fr9 */
                        fr9 = rdf32(r5);
                        r5 += 4u;
                        /* 8c018ad2  mov #4,r0 */
                        /* 8c018ad4  fmov.s @r4+,fr6 */
                        fr6 = rdf32(r6);
                        r4 = r6 + 4u;
                        /* 8c018ad6  fmov.s @r5+,fr8 */
                        fr8 = rdf32(r5);
                        r5 += 4u;
                        /* 8c018ad8  fmov.s @r4+,fr7 */
                        fr7 = rdf32(r4);
                        r4 += 4u;
                        /* 8c018ada  fmov.s @(r0,r15),fr0 */
                        fr0 = rdf32(r15 + 0x4u);
                        /* 8c018adc  fmov.s @r4,fr5 */
                        fr5 = rdf32(r4);
                        /* 8c018ade  fmov.s @r5,fr4 */
                        fr4 = rdf32(r5);
                        /* 8c018ae0  fmac fr0,fr8,fr7 */
                        fr7 = sh4_fmac(fr0, fr8, fr7);
                        /* 8c018ae2  fmac fr0,fr9,fr6 */
                        fr6 = sh4_fmac(fr0, fr9, fr6);
                        /* 8c018ae4  fmac fr0,fr4,fr5 */
                        fr5 = sh4_fmac(fr0, fr4, fr5);
                        /* 8c018ae6  fmov.s fr5,@r4 */
                        wrf32(r4, fr5);
                        /* 8c018ae8  mov #8,r0 */
                        /* 8c018aea  fmov.s fr7,@-r4 */
                        r4 -= 4u;
                        wrf32(r4, fr7);
                        /* 8c018aec  fmov.s fr6,@r6 */
                        wrf32(r6, fr6);
                        /* 8c018aee  fmov.s @(r0,r15),fr3 */
                        fr3 = rdf32(r15 + 0x8u);
                        /* 8c018af0  fmov.s fr3,@r15 */
                        wrf32(r15, fr3);
                    }
                    /* 8c018af2  mov.l @(0x8c018bb8),r5 */
                    /* 8c018af4  mov.l @(0x8c018bb4),r13 */
                    r13 = 0x8c050fe8u;
                    /* 8c018af6  jsr @r13; 8c018af8  mov #2,r4 */
                    r4 = 0x2u;
                    sh4_set_r(13, r13);
                    a.r[0] = 0x2u;
                    a.r[1] = 0x8c0c6cb4u;
                    a.r[2] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    r0 = tc_call(0x8c050fe8u, &a);
                    r9 = sh4_r(9);
                    /* 8c018afa  mov.l @(0x8c018bbc),r13 */
                    r13 = 0x8c040f38u;
                    /* 8c018afc  jsr @r13; 8c018afe  mov r9,r4 */
                    r4 = r9;
                    sh4_set_r(13, r13);
                    a.r[0] = r9;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    r0 = tc_call(0x8c040f38u, &a);
                    r10 = sh4_r(10); r11 = sh4_r(11);
                    /* 8c018b00  mov r15,r1 */
                    /* 8c018b02  add #76,r1 */
                    /* 8c018b04  mov.l r0,@r1 */
                    wr32((r15 + 76u), r0);
                    /* 8c018b06  mov #84,r0 */
                    /* 8c018b08  mov #0,r4 */
                    /* 8c018b0a  mov r11,r3 */
                    /* 8c018b0c  mov.l r4,@(r0,r15) */
                    wr32(r15 + 0x54u, 0x0u);
                    /* 8c018b0e  add #68,r3 */
                    r3 = r11 + 68u;
                    /* 8c018b10  mov #80,r0 */
                    /* 8c018b12  mov r15,r2 */
                    /* 8c018b14  mov.l r4,@(r0,r15) */
                    wr32(r15 + 0x50u, 0x0u);
                    /* 8c018b16  add #60,r2 */
                    r2 = r15 + 60u;
                    /* 8c018b18  mov #72,r0 */
                    /* 8c018b1a  mov.l r10,@(r0,r15) */
                    wr32(r15 + 0x48u, r10);
                    /* 8c018b1c  mov.l @r3,r1 */
                    r1 = rd32(r3);
                    /* 8c018b1e  mov.l @(4,r3),r0 */
                    r0 = rd32(r3 + 4u);
                    /* 8c018b20  mov.l r1,@r2 */
                    wr32(r2, r1);
                    /* 8c018b22  mov.l r0,@(4,r2) */
                    wr32(r2 + 4u, r0);
                    /* 8c018b24  mov.l @(8,r3),r1 */
                    r1 = rd32(r3 + 8u);
                    /* 8c018b26  mov r15,r3 */
                    /* 8c018b28  add #24,r3 */
                    r3 = r15 + 24u;
                    /* 8c018b2a  mov.l r1,@(8,r2) */
                    wr32(r2 + 8u, r1);
                    /* 8c018b2c  mov.l @(20,r11),r2 */
                    r2 = rd32(r11 + 20u);
                    /* 8c018b2e  mov.l @(24,r11),r1 */
                    r1 = rd32(r11 + 24u);
                    /* 8c018b30  mov.l r2,@r3 */
                    wr32(r3, r2);
                    /* 8c018b32  mov.l r1,@(4,r3) */
                    wr32(r3 + 4u, r1);
                    /* 8c018b34  mov.l @(32,r11),r1 */
                    r1 = rd32(r11 + 32u);
                    /* 8c018b36  mov.l @(28,r11),r2 */
                    /* 8c018b38  mov.l r2,@(8,r3) */
                    wr32(r3 + 8u, rd32(r11 + 28u));
                    /* 8c018b3a  mov.l r1,@(12,r3) */
                    wr32(r3 + 12u, r1);
                    /* 8c018b3c  mov.l @(40,r11),r1 */
                    r1 = rd32(r11 + 40u);
                    /* 8c018b3e  mov.l @(36,r11),r2 */
                    /* 8c018b40  mov.l r2,@(16,r3) */
                    wr32(r3 + 16u, rd32(r11 + 36u));
                    /* 8c018b42  mov #56,r0 */
                    r0 = 0x38u;
                    /* 8c018b44  mov.l r1,@(20,r3) */
                    wr32(r3 + 20u, r1);
                    /* 8c018b46  mov.l @(44,r11),r2 */
                    r2 = rd32(r11 + 44u);
                    /* 8c018b48  mov.l @(48,r11),r1 */
                    r1 = rd32(r11 + 48u);
                    /* 8c018b4a  mov.l r2,@(24,r3) */
                    wr32(r3 + 24u, r2);
                    /* 8c018b4c  mov.l @(0x8c018bb8),r4 */
                    r4 = 0x8c0c6cb4u;
                    /* 8c018b4e  mov.l @(0x8c018bc0),r13 */
                    r13 = 0x8c05b410u;
                    /* 8c018b50  mov.l r1,@(28,r3) */
                    wr32(r3 + 28u, r1);
                    /* 8c018b52  mov.l @(52,r11),r2 */
                    /* 8c018b54  mov.l r2,@(32,r3) */
                    wr32(r3 + 32u, rd32(r11 + 52u));
                    /* 8c018b56  fmov.s @r15,fr3 */
                    fr3 = rdf32(r15);
                    /* 8c018b58  jsr @r13; 8c018b5a  fmov.s fr3,@(r0,r4) */
                    wrf32(r0 + r4, fr3);
                    sh4_set_r(13, r13);
                    a.r[0] = 0;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    r0 = tc_call(0x8c05b410u, &a);
                    /* 8c018b5c  mov.l @(0x8c018bb8),r5 */
                    /* 8c018b5e  mov r15,r4 */
                    r4 = r15;
                    /* 8c018b60  mov.l @(0x8c018bc4),r13 */
                    r13 = 0x8c05ba5au;
                    /* 8c018b62  mov #5,r6 */
                    r6 = 0x5u;
                    /* 8c018b64  jsr @r13; 8c018b66  add #24,r4 */
                    r4 += 24u;
                    sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = 0x8c0c6cb4u;
                    a.r[2] = 0x5u;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    r0 = tc_call(0x8c05ba5au, &a);
                    /* 8c018b68  mov.l @(0x8c018bc8),r13 */
                    r13 = 0x8c05b41au;
                    /* 8c018b6a  jsr @r13; 8c018b6c  nop */
                    sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    r0 = tc_call(0x8c05b41au, &a);
                    /* 8c018b6e  mov.l @(0x8c018bcc),r13 */
                    r13 = 0x8c05d42cu;
                    /* 8c018b70  mov r15,r4 */
                    r4 = r15;
                    /* 8c018b72  mov #2,r5 */
                    /* 8c018b74  jsr @r13; 8c018b76  add #24,r4 */
                    r4 += 24u;
                    sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = 0x2u;
                    a.r[2] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    r0 = tc_call(0x8c05d42cu, &a);
                    r9 = sh4_r(9); r11 = sh4_r(11);
                } else {
                    /* 8c018a5c  bra 0x8c018b78; 8c018a5e  nop */
                }
            } else {
                /* 8c018a3c  bra 0x8c018b78; 8c018a3e  nop */
            }
            /* 8c018b78  mov #92,r0 */
            r0 = 0x5cu;
        }
    } else {
        /* 8c0189ea  bra 0x8c018b84; 8c0189ec  nop */
    }
    /* 8c018b84  add #100,r15 */
    r15 += 100u;
    /* 8c018b86  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c018b88  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c018b8a  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c018b8c  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c018b8e  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c018b90  rts; 8c018b92  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
