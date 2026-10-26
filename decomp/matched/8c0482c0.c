#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
/* A denormal as the SH-4's FPU reads it (FPSCR.DN=1): a signed zero. */
static f32 f_dn(f32 x) { u32 u = f2u(x); return (u & 0x7f800000u) ? x : u2f(u & 0x80000000u); }

void fn_8c0482c0(u32 param_r4, s32 param_r5, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0, fl_ = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;
    fr7 = param_fr7;
    fr8 = param_fr8;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fl_; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c0482c0  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0482c2  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0482c4  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c0482c6  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c0482c8  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c0482ca  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c0482cc  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0482ce  add #-124,r15 */
    r15 -= 124u;
    /* 8c0482d0  mov #4,r0 */
    r0 = 0x4u;
    /* 8c0482d2  mov.l @(0x8c0483e8),r2 */
    r2 = 0x8c0a7314u;
    /* 8c0482d4  mov.l @(0x8c0483e4),r3 */
    /* 8c0482d6  mov #0,r12 */
    r12 = 0x0u;
    /* 8c0482d8  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c0482da  mov #20,r0 */
    r0 = 0x14u;
    /* 8c0482dc  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c0482de  fmov.s fr6,@(r0,r15) */
    wrf32(r0 + r15, fr6);
    /* 8c0482e0  fmov.s fr8,@r15 */
    wrf32(r15, fr8);
    /* 8c0482e2  mov.l r4,@(32,r15) */
    wr32(r15 + 32u, r4);
    /* 8c0482e4  mov.l r5,@(40,r15) */
    wr32(r15 + 40u, r5);
    /* 8c0482e6  mov.l r12,@r3 */
    wr32(0x8c0a7308u, 0x0u);
    /* 8c0482e8  fmov.s fr3,@r2 */
    wrf32(r2, fr3);
    /* 8c0482ea  mov.l @(32,r15),r1 */
    /* 8c0482ec  tst r1,r1 */
    /* 8c0482ee  bf 0x8c0482f4 */
    if (rd32(r15 + 32u) != 0) {
        /* 8c0482f4  mov #4,r0 */
        /* 8c0482f6  mov.l @(0x8c0483ec),r4 */
        r4 = 0x8c0d8414u;
        /* 8c0482f8  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x4u);
        /* 8c0482fa  mov #4,r0 */
        r0 = 0x4u;
        /* 8c0482fc  mov.l @(0x8c0483f0),r3 */
        /* 8c0482fe  fmov.s fr3,@r4 */
        wrf32(r4, fr3);
        /* 8c048300  fmov.s fr5,@(r0,r4) */
        wrf32(r0 + r4, fr5);
        /* 8c048302  mov #20,r0 */
        /* 8c048304  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x14u);
        /* 8c048306  mov #8,r0 */
        r0 = 0x8u;
        /* 8c048308  fmov.s fr3,@(r0,r4) */
        wrf32(r0 + r4, fr3);
        /* 8c04830a  mov #12,r0 */
        r0 = 0xcu;
        /* 8c04830c  fmov.s fr7,@(r0,r4) */
        wrf32(r0 + r4, fr7);
        /* 8c04830e  jsr @r3; 8c048310  mov.l @(32,r15),r4 */
        r4 = rd32(r15 + 32u);
        sh4_set_r(12, r12);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c068320u, &a);
        r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
        /* 8c048312  mov.w @(0x8c0483e0),r4 */
        r4 = 0xc17u;
        /* 8c048314  cmp/ge r4,r0 */
        t = (s32)r0 >= (s32)0xc17u;
        /* 8c048316  bf/s 0x8c04831c; 8c048318  mov.l r0,@(36,r15) */
        wr32(r15 + 36u, r0);
        if (t) {
            /* 8c04831a  mov.l r4,@(36,r15) */
            wr32(r15 + 36u, r4);
        }
        /* 8c04831c  mov #4,r0 */
        /* 8c04831e  mov r15,r2 */
        /* 8c048320  add #61,r2 */
        r2 = r15 + 61u;
        /* 8c048322  mov.l @(0x8c0483f8),r1 */
        /* 8c048324  mov r15,r3 */
        /* 8c048326  add #60,r3 */
        /* 8c048328  mov.l r3,@(16,r15) */
        wr32(r15 + 16u, (r15 + 60u));
        /* 8c04832a  mov.l r2,@(24,r15) */
        wr32(r15 + 24u, r2);
        /* 8c04832c  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x4u);
        /* 8c04832e  mov #20,r0 */
        /* 8c048330  fmov.s @(r0,r15),fr3 */
        /* 8c048332  mova @(0x8c0483f4),r0 */
        /* 8c048334  mov.l @(0x8c0483fc),r2 */
        /* 8c048336  fsub fr0,fr3 */
        /* 8c048338  fmov fr3,fr2 */
        fr2 = (rdf32(r15 + 0x14u) - fr0);
        /* 8c04833a  fmov fr0,fr3 */
        fr3 = fr0;
        /* 8c04833c  fmov.s @r0,fr0 */
        fr0 = rdf32(0x8c0483f4u);
        /* 8c04833e  mov #44,r0 */
        r0 = 0x2cu;
        /* 8c048340  fmac fr0,fr2,fr3 */
        fr3 = sh4_fmac(fr0, fr2, fr3);
        /* 8c048342  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c048344  mov.l @(36,r15),r0 */
        /* 8c048346  add r1,r0 */
        /* 8c048348  mov.l r0,@(52,r15) */
        wr32(r15 + 52u, (rd32(r15 + 36u) + 0x8c0d8428u));
        /* 8c04834a  mov.l r2,@(48,r15) */
        wr32(r15 + 48u, 0x8c0d64d4u);
        for (;;) {
            /* 8c04834c  mov #1,r3 */
            /* 8c04834e  mov.w @(0x8c0483e2),r8 */
            r8 = 0xffffe700u;
            /* 8c048350  mov.l r3,@(56,r15) */
            wr32(r15 + 56u, 0x1u);
            /* 8c048352  mov.l @(0x8c048400),r3 */
            r3 = 0x8c0a5a64u;
            /* 8c048354  fmov.s @r15,fr4 */
            fr4 = rdf32(r15);
            /* 8c048356  mov.l @(0x8c048404),r2 */
            /* 8c048358  fldi0 fr6 */
            fr6 = 0.0f;
            /* 8c04835a  fldi0 fr5 */
            fr5 = 0.0f;
            /* 8c04835c  jsr @r2; 8c04835e  mov.l @r3,r4 */
            r4 = rd32(r3);
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = 0;
            a.r[2] = r6;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            r0 = tc_call(0x8c052568u, &a);
            /* 8c048360  mov #4,r0 */
            /* 8c048362  mov.l @(0x8c0483f8),r4 */
            r4 = 0x8c0d8428u;
            /* 8c048364  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x4u);
            /* 8c048366  mov #12,r0 */
            r0 = 0xcu;
            /* 8c048368  mov.l @(0x8c048408),r3 */
            /* 8c04836a  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c04836c  mov #8,r0 */
            r0 = 0x8u;
            /* 8c04836e  fldi0 fr3 */
            fr3 = 0.0f;
            /* 8c048370  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c048372  mov.l @(36,r15),r6 */
            r6 = rd32(r15 + 36u);
            /* 8c048374  jsr @r3; 8c048376  mov.l @(32,r15),r5 */
            r5 = rd32(r15 + 32u);
            a.r[0] = 0x8c0d8428u;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            r0 = tc_call(0x8c04efa8u, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r12 = sh4_r(12);
            /* 8c048378  mov #4,r0 */
            /* 8c04837a  mov.l @(0x8c0483f8),r13 */
            r13 = 0x8c0d8428u;
            /* 8c04837c  mov.l @(52,r15),r2 */
            r2 = rd32(r15 + 52u);
            /* 8c04837e  mov r12,r11 */
            r11 = r12;
            /* 8c048380  mov.b r12,@r2 */
            wr8(r2, (u8)r12);
            /* 8c048382  mov.l @(48,r15),r3 */
            r3 = rd32(r15 + 48u);
            /* 8c048384  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x4u);
            /* 8c048386  mova @(0x8c04840c),r0 */
            /* 8c048388  fmov.s fr3,@r3 */
            wrf32(r3, fr3);
            /* 8c04838a  fmov.s @r0,fr3 */
            fr3 = rdf32(0x8c04840cu);
            /* 8c04838c  mov #28,r0 */
            r0 = 0x1cu;
            /* 8c04838e  fmov.s @r15,fr2 */
            /* 8c048390  fmul fr3,fr2 */
            fr2 = rdf32(r15) * fr3;
            /* 8c048392  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c048394  mov.b @r13,r3 */
            /* 8c048396  tst r3,r3 */
            t = (u32)(s32)(s8)rd8(0x8c0d8428u) == 0;
            /* 8c048398  bf/s 0x8c0483a0; 8c04839a  mov r12,r10 */
            r10 = r12;
            if (!t) {
                for (;;) {
                    /* 8c0483a0  mov r11,r3 */
                    /* 8c0483a2  shll2 r3 */
                    /* 8c0483a4  mov r11,r2 */
                    /* 8c0483a6  mov.l @(0x8c048410),r0 */
                    /* 8c0483a8  add r2,r3 */
                    /* 8c0483aa  mov r15,r6 */
                    /* 8c0483ac  shll2 r3 */
                    /* 8c0483ae  mov.l r13,@(r0,r3) */
                    wr32((((r11 << 2) + r11) << 2) + 0x8c0d64dcu, r13);
                    /* 8c0483b0  add #60,r6 */
                    r6 = r15 + 60u;
                    /* 8c0483b2  mov.b @r13,r3 */
                    /* 8c0483b4  tst r3,r3 */
                    t = (u32)(s32)(s8)rd8(r13) == 0;
                    /* 8c0483b6  bt/s 0x8c048428; 8c0483b8  mov r12,r4 */
                    r4 = r12;
                    if (!t) {
                        for (;;) {
                            /* 8c0483ba  mov.b @r13,r3 */
                            /* 8c0483bc  mov #32,r2 */
                            /* 8c0483be  extu.b r3,r3 */
                            r3 = (u32)(s32)(s8)rd8(r13) & 0xffu;
                            /* 8c0483c0  cmp/gt r2,r3 */
                            /* 8c0483c2  bt 0x8c048414 */
                            if ((s32)r3 > (s32)0x20u) {
                                /* 8c048414  mov.b @r13+,r3 */
                                r3 = (u32)(s32)(s8)rd8(r13);
                                /* 8c048416  mov #63,r2 */
                                /* 8c048418  add #1,r4 */
                                /* 8c04841c  mov.b r3,@r6 */
                                wr8(r6, (u8)r3);
                                /* 8c04841e  bt/s 0x8c048428; 8c048420  add #1,r6 */
                                r6 += 1u;
                                r13 += 1u;
                                r4 += 1u;
                                /* 8c04841a  cmp/ge r2,r4 */
                                t = (s32)r4 >= (s32)0x3fu;
                                /* 8c048422  mov.b @r13,r3 */
                                /* 8c048424  tst r3,r3 */
                                /* 8c048426  bf 0x8c0483ba */
                                if (t || (u32)(s32)(s8)rd8(r13) == 0) break;
                            } else {
                                /* 8c0483c4  bra 0x8c0483cc; 8c0483c6  nop */
                                for (;;) {
                                    /* 8c0483cc  mov.b @r13,r5 */
                                    r5 = (u32)(s32)(s8)rd8(r13);
                                    /* 8c0483ce  mov #32,r2 */
                                    /* 8c0483d0  extu.b r5,r3 */
                                    /* 8c0483d2  cmp/gt r2,r3 */
                                    /* 8c0483d4  bt 0x8c048428 */
                                    if ((s32)(r5 & 0xffu) > (s32)0x20u) {
                                        fl_ = 1u;
                                        break;
                                    }
                                    /* 8c0483d6  extu.b r5,r1 */
                                    /* 8c0483d8  tst r1,r1 */
                                    /* 8c0483da  bf 0x8c0483c8 */
                                    if ((r5 & 0xffu) == 0) {
                                        /* 8c0483dc  bra 0x8c048428; 8c0483de  nop */
                                        fl_ = 1u;
                                        break;
                                    }
                                    /* 8c0483c8  mov.b r12,@r13 */
                                    wr8(r13, (u8)r12);
                                    /* 8c0483ca  add #1,r13 */
                                    r13 += 1u;
                                }
                                if (fl_ == 1u) {
                                    fl_ = 0u;
                                    break;
                                }
                            }
                        }
                    }
                    /* 8c048428  tst r4,r4 */
                    t = r4 == 0;
                    /* 8c04842a  bf/s 0x8c048432; 8c04842c  mov.b r12,@r6 */
                    wr8(r6, (u8)r12);
                    if (!t) {
                        /* 8c048432  mov.l @(16,r15),r4 */
                        /* 8c048434  mov.w @(0x8c0484e4),r3 */
                        /* 8c048436  mov.b @r4,r4 */
                        r4 = (u32)(s32)(s8)rd8(rd32(r15 + 16u));
                        /* 8c048438  extu.b r4,r9 */
                        r9 = r4 & 0xffu;
                        /* 8c04843a  cmp/eq r3,r9 */
                        /* 8c04843c  bt 0x8c048452 */
                        /* 8c04843e  mov.w @(0x8c0484e6),r1 */
                        /* 8c048440  cmp/eq r1,r9 */
                        /* 8c048442  bt 0x8c048452 */
                        /* 8c048444  mov r9,r0 */
                        /* 8c048446  nop */
                        /* 8c048448  cmp/eq #64,r0 */
                        /* 8c04844a  bt 0x8c048452 */
                        /* 8c04844c  mov.w @(0x8c0484e8),r2 */
                        /* 8c04844e  cmp/eq r2,r9 */
                        /* 8c048450  bf 0x8c0484f8 */
                        if (r9 == 0xa7u || r9 == 0xb5u || r9 == 0x40u || r9 == 0xa4u) {
                            /* 8c048452  mov.l @(0x8c0484f0),r3 */
                            /* 8c048454  mov #1,r2 */
                            /* 8c048456  mov.w @(0x8c0484ea),r8 */
                            r8 = 0xffffe700u;
                            /* 8c048458  mov.l r2,@r3 */
                            wr32(0x8c0d8424u, 0x1u);
                            /* 8c04845a  mov.l @(16,r15),r1 */
                            /* 8c04845c  mov.b @r1,r2 */
                            /* 8c04845e  mov.w @(0x8c0484e6),r1 */
                            /* 8c048460  extu.b r2,r2 */
                            /* 8c048462  cmp/eq r1,r2 */
                            /* 8c048464  bf 0x8c04846a */
                            if (((u32)(s32)(s8)rd8(rd32(r15 + 16u)) & 0xffu) != 0xb5u) {
                                /* 8c04846a  mov.l @(16,r15),r0 */
                                /* 8c04846c  mov.b @r0,r0 */
                                /* 8c04846e  extu.b r0,r0 */
                                /* 8c048470  cmp/eq #64,r0 */
                                /* 8c048472  bf 0x8c048476 */
                                if (((u32)(s32)(s8)rd8(rd32(r15 + 16u)) & 0xffu) == 0x40u) {
                                    /* 8c048474  mov.w @(0x8c0484ec),r8 */
                                    r8 = 0xffffc833u;
                                }
                            } else {
                                /* 8c048466  bra 0x8c048476; 8c048468  mov #-1,r8 */
                                r8 = 0xffffffffu;
                            }
                            /* 8c048476  mov.l @(24,r15),r3 */
                            /* 8c048478  mov.b @r3,r2 */
                            r2 = (u32)(s32)(s8)rd8(rd32(r15 + 24u));
                            /* 8c04847a  tst r2,r2 */
                            /* 8c04847c  bt 0x8c048482 */
                            if (r2 == 0) {
                                /* 8c048482  mov.w @(0x8c0484e4),r1 */
                                /* 8c048484  cmp/eq r1,r9 */
                                /* 8c048486  bf 0x8c048492 */
                                /* 8c048488  mov.l @(40,r15),r0 */
                                /* 8c04848a  cmp/eq #1,r0 */
                                /* 8c04848c  bf 0x8c048492 */
                                if (r9 == 0xa7u && rd32(r15 + 40u) == 0x1u) {
                                    /* 8c04848e  bra 0x8c048622; 8c048490  nop */
                                    break;
                                }
                                /* 8c048492  mov.l @(24,r15),r3 */
                                /* 8c048494  mov.b @r3,r2 */
                                r2 = (u32)(s32)(s8)rd8(rd32(r15 + 24u));
                                /* 8c048496  tst r2,r2 */
                                /* 8c048498  bt 0x8c04849e */
                                if (r2 == 0) {
                                    /* 8c04849e  mov.w @(0x8c0484e8),r2 */
                                    /* 8c0484a0  cmp/eq r2,r9 */
                                    t = r9 == 0xa4u;
                                    /* 8c0484a2  bf/s 0x8c0484c2; 8c0484a4  mov r11,r10 */
                                    r10 = r11;
                                    if (!t) {
                                        /* 8c0484c2  mov #4,r0 */
                                        /* 8c0484c4  fmov.s @(r0,r15),fr3 */
                                        fr3 = rdf32(r15 + 0x4u);
                                        /* 8c0484c6  tst r11,r11 */
                                        t = r11 == 0;
                                        /* 8c0484c8  mov #12,r0 */
                                        r0 = 0xcu;
                                        /* 8c0484ca  bf/s 0x8c0484d2; 8c0484cc  fmov.s fr3,@(r0,r15) */
                                        wrf32(r0 + r15, fr3);
                                        if (!t) {
                                            /* 8c0484d2  mova @(0x8c0484f4),r0 */
                                            /* 8c0484d4  fmov.s @r15,fr3 */
                                            fr3 = rdf32(r15);
                                            /* 8c0484d6  fmov.s @r0,fr0 */
                                            fr0 = rdf32(0x8c0484f4u);
                                            /* 8c0484d8  mov #8,r0 */
                                            /* 8c0484da  fmov.s @(r0,r15),fr2 */
                                            fr2 = rdf32(r15 + 0x8u);
                                            /* 8c0484dc  mov #8,r0 */
                                            r0 = 0x8u;
                                            /* 8c0484de  fmac fr0,fr3,fr2 */
                                            fr2 = sh4_fmac(fr0, fr3, fr2);
                                            /* 8c0484e0  bra 0x8c048618; 8c0484e2  fmov.s fr2,@(r0,r15) */
                                            wrf32(r0 + r15, fr2);
                                        } else {
                                            /* 8c0484ce  bra 0x8c048618; 8c0484d0  nop */
                                        }
                                    } else {
                                        /* 8c0484a6  mov #44,r0 */
                                        /* 8c0484a8  mov.l @(0x8c0484f0),r3 */
                                        r3 = 0x8c0d8424u;
                                        /* 8c0484aa  fmov.s @(r0,r15),fr3 */
                                        fr3 = rdf32(r15 + 0x2cu);
                                        /* 8c0484ac  mov #12,r0 */
                                        r0 = 0xcu;
                                        /* 8c0484ae  fmov.s fr3,@(r0,r15) */
                                        wrf32(r0 + r15, fr3);
                                        /* 8c0484b0  mov #28,r0 */
                                        /* 8c0484b2  fmov.s @(r0,r15),fr3 */
                                        fr3 = rdf32(r15 + 0x1cu);
                                        /* 8c0484b4  mov #8,r0 */
                                        /* 8c0484b6  fmov.s @(r0,r15),fr2 */
                                        fr2 = rdf32(r15 + 0x8u);
                                        /* 8c0484b8  mov #8,r0 */
                                        r0 = 0x8u;
                                        /* 8c0484ba  fadd fr3,fr2 */
                                        fr2 = fr2 + fr3;
                                        /* 8c0484bc  fmov.s fr2,@(r0,r15) */
                                        wrf32(r0 + r15, fr2);
                                        /* 8c0484be  bra 0x8c048618; 8c0484c0  mov.l r12,@r3 */
                                        wr32(r3, r12);
                                    }
                                } else {
                                    /* 8c04849a  bra 0x8c048618; 8c04849c  nop */
                                }
                            } else {
                                /* 8c04847e  bra 0x8c048618; 8c048480  nop */
                            }
                        } else {
                            /* 8c0484f8  mov.l @(0x8c04875c),r2 */
                            /* 8c0484fa  mov r15,r4 */
                            r4 = r15;
                            /* 8c0484fc  jsr @r2; 8c0484fe  add #60,r4 */
                            r4 += 60u;
                            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(13, r13);
                            a.r[0] = r4;
                            a.r[1] = 0;
                            a.r[2] = r6;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.fr[2] = 0;
                            r0 = tc_call(0x8c052e5au, &a);
                            fr0 = u2f(r0);
                            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            /* 8c048500  mov #12,r0 */
                            /* 8c048502  fmov fr0,fr4 */
                            fr4 = fr0;
                            /* 8c048504  fmov.s @(r0,r15),fr3 */
                            fr3 = rdf32(r15 + 0xcu);
                            /* 8c048506  mov #20,r0 */
                            /* 8c048508  fmov.s @(r0,r15),fr2 */
                            fr2 = rdf32(r15 + 0x14u);
                            /* 8c04850a  fadd fr4,fr3 */
                            fr3 = fr3 + fr4;
                            /* 8c04850c  mov.l @(0x8c048760),r6 */
                            r6 = 0x8c0d64d4u;
                            /* 8c04850e  fcmp/gt fr2,fr3 */
                            /* 8c048510  bf 0x8c0485dc */
                            if (fr3 > fr2) {
                                /* 8c048512  mov r10,r2 */
                                /* 8c048514  shll2 r2 */
                                /* 8c048516  mov r10,r3 */
                                /* 8c048518  add r3,r2 */
                                /* 8c04851a  shll2 r2 */
                                /* 8c04851c  add r6,r2 */
                                /* 8c04851e  fmov.s @r2,fr3 */
                                /* 8c048520  fsub fr3,fr2 */
                                fr2 = fr2 - rdf32(((((r10 << 2) + r10) << 2) + r6));
                                /* 8c048522  fcmp/gt fr2,fr4 */
                                /* 8c048524  bf 0x8c048538 */
                                if (fr4 > fr2) {
                                    /* 8c048526  mova @(0x8c048764),r0 */
                                    /* 8c048528  fmov.s @r15,fr2 */
                                    /* 8c04852a  fmov.s @r0,fr3 */
                                    /* 8c04852c  fmov.s @r15,fr1 */
                                    /* 8c04852e  fmul fr3,fr2 */
                                    /* 8c048530  fsub fr2,fr1 */
                                    fr1 = rdf32(r15) - (rdf32(r15) * rdf32(0x8c048764u));
                                    /* 8c048532  fmov.s fr1,@r15 */
                                    wrf32(r15, fr1);
                                    /* 8c048534  bra 0x8c048622; 8c048536  mov.l r12,@(56,r15) */
                                    wr32(r15 + 56u, r12);
                                    break;
                                }
                                /* 8c048538  mov.l @(0x8c048768),r3 */
                                /* 8c04853a  mov.l @r3,r2 */
                                /* 8c04853c  tst r2,r2 */
                                /* 8c04853e  bt 0x8c0485c4 */
                                if (rd32(0x8c0d8424u) != 0) {
                                    /* 8c048540  mov r10,r5 */
                                    /* 8c048542  mov r10,r2 */
                                    /* 8c048544  shll2 r5 */
                                    r5 = r10 << 2;
                                    /* 8c048546  mov r10,r4 */
                                    r4 = r10;
                                    /* 8c048548  add r2,r5 */
                                    r5 += r10;
                                    /* 8c04854a  cmp/ge r11,r4 */
                                    t = (s32)r10 >= (s32)r11;
                                    /* 8c04854c  shll2 r5 */
                                    r5 <<= 2;
                                    /* 8c04854e  fldi0 fr6 */
                                    fr6 = 0.0f;
                                    /* 8c048550  bt/s 0x8c048562; 8c048552  add r6,r5 */
                                    r5 += r6;
                                    if (!t) {
                                        do {
                                            /* 8c048554  mov #12,r0 */
                                            /* 8c048556  fmov.s @(r0,r5),fr3 */
                                            fr3 = rdf32(r5 + 0xcu);
                                            /* 8c048558  add #1,r4 */
                                            r4 += 1u;
                                            /* 8c04855a  cmp/ge r11,r4 */
                                            t = (s32)r4 >= (s32)r11;
                                            /* 8c04855c  fadd fr3,fr6 */
                                            fr6 = fr6 + fr3;
                                            /* 8c04855e  bf/s 0x8c048554; 8c048560  add #20,r5 */
                                            r5 += 20u;
                                        } while (!t);
                                    }
                                    /* 8c048562  mov r11,r4 */
                                    /* 8c048564  sub r10,r4 */
                                    r4 = r11 - r10;
                                    /* 8c048566  dt r4 */
                                    r4 -= 1u; t = r4 == 0;
                                    /* 8c048568  bt 0x8c04858a */
                                    if (t) {
                                        /* 8c04858a  fldi0 fr5 */
                                        fr5 = 0.0f;
                                    } else {
                                        /* 8c04856a  mov r10,r2 */
                                        /* 8c04856c  shll2 r2 */
                                        /* 8c04856e  mov r10,r3 */
                                        /* 8c048570  add r3,r2 */
                                        /* 8c048572  shll2 r2 */
                                        r2 = ((r10 << 2) + r10) << 2;
                                        /* 8c048574  lds r4,fpul */
                                        fpul = r4;
                                        /* 8c048576  mov #20,r0 */
                                        /* 8c048578  add r6,r2 */
                                        r2 += r6;
                                        /* 8c04857a  fmov.s @(r0,r15),fr2 */
                                        /* 8c04857c  fmov.s @r2,fr3 */
                                        /* 8c04857e  fsub fr3,fr2 */
                                        fr2 = rdf32(r15 + 0x14u) - rdf32(r2);
                                        /* 8c048580  float fpul,fr3 */
                                        fr3 = (f32)(s32)fpul;
                                        /* 8c048582  fsub fr6,fr2 */
                                        /* 8c048584  fmov fr2,fr5 */
                                        fr5 = (f_dn(fr2) - fr6);
                                        /* 8c048586  bra 0x8c04858c; 8c048588  fdiv fr3,fr5 */
                                        fr5 = fr5 / fr3;
                                    }
                                    /* 8c04858c  mov r10,r4 */
                                    /* 8c04858e  add #1,r4 */
                                    r4 = r10 + 1u;
                                    /* 8c048590  mov r4,r5 */
                                    /* 8c048592  add #-1,r5 */
                                    r5 = r4 - 1u;
                                    /* 8c048594  mov r5,r3 */
                                    r3 = r5;
                                    /* 8c048596  shll2 r5 */
                                    r5 <<= 2;
                                    /* 8c048598  mov r4,r7 */
                                    /* 8c04859a  add r3,r5 */
                                    r5 += r3;
                                    /* 8c04859c  mov r4,r3 */
                                    /* 8c04859e  shll2 r7 */
                                    /* 8c0485a0  add r3,r7 */
                                    r7 = (r4 << 2) + r4;
                                    /* 8c0485a2  cmp/ge r11,r4 */
                                    t = (s32)r4 >= (s32)r11;
                                    /* 8c0485a4  shll2 r5 */
                                    r5 <<= 2;
                                    /* 8c0485a6  shll2 r7 */
                                    r7 <<= 2;
                                    /* 8c0485a8  add r6,r5 */
                                    r5 += r6;
                                    /* 8c0485aa  bt/s 0x8c0485c4; 8c0485ac  add r6,r7 */
                                    r7 += r6;
                                    if (!t) {
                                        do {
                                            /* 8c0485ae  mov #12,r0 */
                                            /* 8c0485b0  fmov.s @r5,fr2 */
                                            fr2 = rdf32(r5);
                                            /* 8c0485b2  fmov.s @(r0,r5),fr3 */
                                            fr3 = rdf32(r5 + 0xcu);
                                            /* 8c0485b4  add #1,r4 */
                                            r4 += 1u;
                                            /* 8c0485b6  cmp/ge r11,r4 */
                                            t = (s32)r4 >= (s32)r11;
                                            /* 8c0485b8  add #20,r5 */
                                            r5 += 20u;
                                            /* 8c0485ba  fadd fr3,fr2 */
                                            /* 8c0485bc  fadd fr5,fr2 */
                                            fr2 = (fr2 + fr3) + fr5;
                                            /* 8c0485be  fmov.s fr2,@r7 */
                                            wrf32(r7, fr2);
                                            /* 8c0485c0  bf/s 0x8c0485ae; 8c0485c2  add #20,r7 */
                                            r7 += 20u;
                                        } while (!t);
                                    }
                                }
                                /* 8c0485c4  mov #4,r0 */
                                /* 8c0485c6  mov r11,r10 */
                                r10 = r11;
                                /* 8c0485c8  fmov.s @(r0,r15),fr3 */
                                fr3 = rdf32(r15 + 0x4u);
                                /* 8c0485ca  mov #12,r0 */
                                r0 = 0xcu;
                                /* 8c0485cc  fmov.s fr3,@(r0,r15) */
                                wrf32(r0 + r15, fr3);
                                /* 8c0485ce  mov #28,r0 */
                                /* 8c0485d0  fmov.s @(r0,r15),fr3 */
                                fr3 = rdf32(r15 + 0x1cu);
                                /* 8c0485d2  mov #8,r0 */
                                /* 8c0485d4  fmov.s @(r0,r15),fr2 */
                                fr2 = rdf32(r15 + 0x8u);
                                /* 8c0485d6  mov #8,r0 */
                                r0 = 0x8u;
                                /* 8c0485d8  fadd fr3,fr2 */
                                fr2 = fr2 + fr3;
                                /* 8c0485da  fmov.s fr2,@(r0,r15) */
                                wrf32(r0 + r15, fr2);
                            }
                            /* 8c0485dc  mov r11,r4 */
                            /* 8c0485de  shll2 r4 */
                            /* 8c0485e0  mov r11,r3 */
                            /* 8c0485e2  mov.l @(0x8c048760),r2 */
                            /* 8c0485e4  mov #12,r0 */
                            /* 8c0485e6  add r3,r4 */
                            r4 = (r11 << 2) + r11;
                            /* 8c0485e8  fmov.s @(r0,r15),fr3 */
                            fr3 = rdf32(r15 + 0xcu);
                            /* 8c0485ea  shll2 r4 */
                            r4 <<= 2;
                            /* 8c0485ec  add r2,r4 */
                            r4 += 0x8c0d64d4u;
                            /* 8c0485ee  mov #8,r0 */
                            /* 8c0485f0  fmov.s fr3,@r4 */
                            wrf32(r4, fr3);
                            /* 8c0485f2  fmov.s @(r0,r15),fr3 */
                            fr3 = rdf32(r15 + 0x8u);
                            /* 8c0485f4  mov #4,r0 */
                            r0 = 0x4u;
                            /* 8c0485f6  add #1,r11 */
                            r11 += 1u;
                            /* 8c0485f8  fmov.s fr3,@(r0,r4) */
                            wrf32(r0 + r4, fr3);
                            /* 8c0485fa  mov #12,r0 */
                            r0 = 0xcu;
                            /* 8c0485fc  fmov.s fr4,@(r0,r4) */
                            wrf32(r0 + r4, fr4);
                            /* 8c0485fe  mov #12,r0 */
                            /* 8c048600  mov.l r8,@(16,r4) */
                            wr32(r4 + 16u, r8);
                            /* 8c048602  fmov.s @(r0,r15),fr3 */
                            fr3 = rdf32(r15 + 0xcu);
                            /* 8c048604  mov #12,r0 */
                            r0 = 0xcu;
                            /* 8c048606  fadd fr4,fr3 */
                            fr3 = fr3 + fr4;
                            /* 8c048608  fmov.s fr3,@(r0,r15) */
                            wrf32(r0 + r15, fr3);
                            /* 8c04860a  mova @(0x8c04876c),r0 */
                            /* 8c04860c  fmov.s @r0,fr0 */
                            fr0 = rdf32(0x8c04876cu);
                            /* 8c04860e  mov #12,r0 */
                            r0 = 0xcu;
                            /* 8c048610  fmov.s @r15,fr2 */
                            /* 8c048612  fmov fr3,fr1 */
                            /* 8c048614  fmac fr0,fr2,fr1 */
                            fr1 = sh4_fmac(fr0, rdf32(r15), fr3);
                            /* 8c048616  fmov.s fr1,@(r0,r15) */
                            wrf32(r0 + r15, fr1);
                        }
                    } else {
                        /* 8c04842e  bra 0x8c048618; 8c048430  nop */
                    }
                    /* 8c048618  mov.b @r13,r3 */
                    /* 8c04861a  tst r3,r3 */
                    /* 8c04861c  bt 0x8c048622 */
                    if ((u32)(s32)(s8)rd8(r13) == 0) break;
                    /* 8c04861e  bra 0x8c0483a0; 8c048620  nop */
                }
            } else {
                /* 8c04839c  bra 0x8c048622; 8c04839e  nop */
            }
            /* 8c048622  mov.l @(56,r15),r3 */
            /* 8c048624  tst r3,r3 */
            /* 8c048626  bf 0x8c04862c */
            if (rd32(r15 + 56u) != 0) break;
            /* 8c048628  bra 0x8c04834c; 8c04862a  nop */
        }
        /* 8c04862c  mov.l @(0x8c048774),r2 */
        r2 = 0x8c0a7310u;
        /* 8c04862e  mov #8,r0 */
        /* 8c048630  mov.l @(0x8c04877c),r1 */
        r1 = 0x8c0a7314u;
        /* 8c048632  mov.l @(0x8c048770),r3 */
        /* 8c048634  mov.l r11,@r3 */
        wr32(0x8c0a7308u, r11);
        /* 8c048636  fmov.s @r15,fr3 */
        fr3 = rdf32(r15);
        /* 8c048638  fmov.s fr3,@r2 */
        wrf32(r2, fr3);
        /* 8c04863a  fmov.s @(r0,r15),fr3 */
        /* 8c04863c  mova @(0x8c048778),r0 */
        /* 8c04863e  fmov.s @r0,fr0 */
        /* 8c048640  fmov.s @r15,fr2 */
        /* 8c048642  fmac fr0,fr2,fr3 */
        fr3 = sh4_fmac(rdf32(0x8c048778u), rdf32(r15), rdf32(r15 + 0x8u));
        /* 8c048644  fmov.s fr3,@r1 */
        wrf32(r1, fr3);
    } else {
        /* 8c0482f0  bra 0x8c048646; 8c0482f2  nop */
    }
    /* 8c048646  add #124,r15 */
    r15 += 124u;
    /* 8c048648  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04864a  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c04864c  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c04864e  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c048650  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c048652  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c048654  rts; 8c048656  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
