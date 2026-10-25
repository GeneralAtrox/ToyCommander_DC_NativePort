#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c011f6c(s32 param_1, u32 param_s2, u32 param_s5)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, macl = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_s2;
    (void)param_s5;
    r4 = (u32)param_1;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)macl; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9;
    /* 8c011f6c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c011f6e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c011f70  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c011f72  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c011f74  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c011f76  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c011f78  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c011f7a  mov.w @(0x8c012034),r0 */
    /* 8c011f7c  add r0,r15 */
    r15 += 0xffffff60u;
    /* 8c011f7e  mov.w @(0x8c012036),r3 */
    /* 8c011f80  mov r4,r2 */
    /* 8c011f82  mov.l @(0x8c012048),r1 */
    /* 8c011f84  mul.l r3,r2 */
    macl = r4 * 0x26cu;
    /* 8c011f86  mov.w @(0x8c012038),r0 */
    /* 8c011f88  mov.w @(0x8c01203c),r3 */
    /* 8c011f8a  mov.l r4,@(24,r15) */
    wr32(r15 + 24u, r4);
    /* 8c011f8c  sts macl,r11 */
    /* 8c011f8e  add r1,r11 */
    r11 = macl + 0x8c0d5904u;
    /* 8c011f90  mov.l @(r0,r11),r2 */
    r2 = rd32(r11 + 0x84u);
    /* 8c011f92  mov.w @(0x8c01203a),r0 */
    /* 8c011f94  mov r2,r8 */
    /* 8c011f96  mov r2,r9 */
    /* 8c011f98  mov.l r2,@(8,r15) */
    wr32(r15 + 8u, r2);
    /* 8c011f9a  mov.l @(r0,r8),r8 */
    r8 = rd32(r2 + 0x108u);
    /* 8c011f9c  add #4,r0 */
    /* 8c011f9e  mov.l @(r0,r9),r9 */
    r9 = rd32(r2 + 0x10cu);
    /* 8c011fa0  add r8,r3 */
    /* 8c011fa2  mov.w @(0x8c01203e),r0 */
    /* 8c011fa4  mov.l r3,@(20,r15) */
    wr32(r15 + 20u, (r8 + 0xa8u));
    /* 8c011fa6  mov.l @(r0,r9),r10 */
    r10 = rd32(r9 + 0x2ccu);
    /* 8c011fa8  mov.l @(0x8c01204c),r3 */
    /* 8c011faa  cmp/gt r3,r10 */
    t = (s32)r10 > (s32)0x8000u;
    /* 8c011fac  bf/s 0x8c011fb4; 8c011fae  mov r8,r12 */
    r12 = r8;
    if (t) {
        /* 8c011fb0  mov.l @(0x8c012050),r1 */
        /* 8c011fb2  sub r1,r10 */
        r10 -= 0x00010000u;
    }
    /* 8c011fb4  mov.l @(0x8c012054),r3 */
    /* 8c011fb6  mov.w @(0x8c012040),r13 */
    r13 = 0x400u;
    /* 8c011fb8  jsr @r3; 8c011fba  mov r10,r4 */
    r4 = r10;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r10;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c067f80u, &a);
    r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c011fbc  cmp/ge r13,r0 */
    /* 8c011fbe  bt 0x8c011fc4 */
    if ((s32)r0 < (s32)r13) {
        /* 8c011fc0  bra 0x8c011fdc; 8c011fc2  mov #0,r10 */
        r10 = 0x0u;
    } else {
        /* 8c011fc4  cmp/pl r10 */
        /* 8c011fc6  bf 0x8c011fcc */
        if ((s32)r10 > 0) {
            /* 8c011fc8  bra 0x8c011fce; 8c011fca  sub r13,r10 */
            r10 -= r13;
        } else {
            /* 8c011fcc  add r13,r10 */
            r10 += r13;
        }
        /* 8c011fce  lds r10,fpul */
        /* 8c011fd0  mova @(0x8c012058),r0 */
        /* 8c011fd2  fmov.s @r0,fr2 */
        /* 8c011fd4  float fpul,fr3 */
        /* 8c011fd6  fmul fr2,fr3 */
        /* 8c011fd8  ftrc fr3,fpul */
        fpul = (u32)sh4_ftrc((((f32)(s32)r10) * rdf32(0x8c012058u)));
        /* 8c011fda  sts fpul,r10 */
        r10 = fpul;
    }
    /* 8c011fdc  mov.w @(0x8c012042),r0 */
    r0 = 0x1b4u;
    /* 8c011fde  mov.l @(0x8c01205c),r3 */
    /* 8c011fe0  mov.l @(r0,r11),r2 */
    /* 8c011fe2  cmp/eq r3,r2 */
    /* 8c011fe4  bt 0x8c012000 */
    if (rd32(r11 + 0x1b4u) != 0x000a0000u) {
        /* 8c011fe6  mov.l @(r0,r11),r2 */
        /* 8c011fe8  mova @(0x8c012060),r0 */
        /* 8c011fea  fmov.s @r0,fr0 */
        /* 8c011fec  mova @(0x8c012058),r0 */
        /* 8c011fee  lds r2,fpul */
        /* 8c011ff0  float fpul,fr3 */
        /* 8c011ff2  lds r10,fpul */
        /* 8c011ff4  float fpul,fr2 */
        /* 8c011ff6  fmul fr0,fr2 */
        /* 8c011ff8  fmov.s @r0,fr0 */
        /* 8c011ffa  fmac fr0,fr3,fr2 */
        fr2 = sh4_fmac(rdf32(0x8c012058u), ((f32)(s32)rd32(r0 + r11)), (((f32)(s32)r10) * rdf32(0x8c012060u)));
        /* 8c011ffc  ftrc fr2,fpul */
        fpul = (u32)sh4_ftrc(fr2);
        /* 8c011ffe  sts fpul,r10 */
        r10 = fpul;
    }
    /* 8c012000  mov.w @(0x8c012042),r0 */
    /* 8c012002  mov r12,r5 */
    /* 8c012004  mov.w @(0x8c012044),r4 */
    r4 = 0xe0u;
    /* 8c012006  add #36,r5 */
    r5 = r12 + 36u;
    /* 8c012008  mov.l @(0x8c012064),r3 */
    /* 8c01200a  mov.l r10,@(r0,r11) */
    wr32(r11 + 0x1b4u, r10);
    /* 8c01200c  jsr @r3; 8c01200e  add r15,r4 */
    r4 += r15;
    sh4_set_r(10, r10);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c061378u, &a);
    fr0 = u2f(r0);
    r12 = sh4_r(12);
    /* 8c012010  fsqrt fr0 */
    fr0 = sh4_fsqrt_rm(fr0);
    /* 8c012012  mov #16,r0 */
    r0 = 0x10u;
    /* 8c012014  mov.l @(0x8c012068),r3 */
    /* 8c012016  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c012018  mov #32,r0 */
    /* 8c01201a  fmov.s @(r0,r12),fr6 */
    fr6 = rdf32(r12 + 0x20u);
    /* 8c01201c  mov #20,r0 */
    /* 8c01201e  fmov.s @(r0,r12),fr5 */
    fr5 = rdf32(r12 + 0x14u);
    /* 8c012020  mov #8,r0 */
    /* 8c012022  fmov.s @(r0,r12),fr4 */
    fr4 = rdf32(r12 + 0x8u);
    /* 8c012024  jsr @r3; 8c012026  mov.l @(20,r15),r4 */
    r4 = rd32(r15 + 20u);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    r0 = tc_call(0x8c061394u, &a);
    fr0 = u2f(r0);
    r9 = sh4_r(9); r12 = sh4_r(12);
    /* 8c012028  fldi0 fr3 */
    /* 8c01202a  fcmp/gt fr0,fr3 */
    /* 8c01202c  bf 0x8c01206c */
    if ((0.0f) > fr0) {
        /* 8c01202e  mov.w @(0x8c012046),r0 */
        r0 = 0x2dcu;
        /* 8c012030  bra 0x8c01206e; 8c012032  nop */
    } else {
        /* 8c01206c  mov.w @(0x8c0121b2),r0 */
        r0 = 0x2e0u;
    }
    /* 8c01206e  mov.w @(0x8c0121b4),r4 */
    /* 8c012070  mov r12,r6 */
    /* 8c012072  add #36,r6 */
    r6 = r12 + 36u;
    /* 8c012074  mov r15,r7 */
    /* 8c012076  add r15,r4 */
    r4 = 0xe0u + r15;
    /* 8c012078  fmov.s @(r0,r9),fr2 */
    fr2 = rdf32(r0 + r9);
    /* 8c01207a  add #112,r7 */
    r7 = r15 + 112u;
    /* 8c01207c  mov.l @(0x8c0121c8),r2 */
    /* 8c01207e  mov r7,r5 */
    /* 8c012080  add #8,r5 */
    r5 = r7 + 8u;
    /* 8c012082  mov #12,r0 */
    r0 = 0xcu;
    /* 8c012084  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c012086  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c012088  fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4u;
    /* 8c01208a  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c01208c  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c01208e  fsub fr6,fr8 */
    fr8 = fr8 - fr6;
    /* 8c012090  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c012092  mov r15,r4 */
    r4 = r15;
    /* 8c012094  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c012096  fsub fr7,fr9 */
    fr9 = fr9 - fr7;
    /* 8c012098  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c01209a  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c01209c  fmov.s fr9,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr9);
    /* 8c01209e  mov r15,r5 */
    /* 8c0120a0  add #112,r5 */
    r5 = r15 + 112u;
    /* 8c0120a2  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c0120a4  jsr @r2; 8c0120a6  add #112,r4 */
    r4 += 112u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c061318u, &a);
    /* 8c0120a8  mov.l @(0x8c0121cc),r3 */
    /* 8c0120aa  mov r15,r4 */
    r4 = r15;
    /* 8c0120ac  mov.l @(20,r15),r5 */
    r5 = rd32(r15 + 20u);
    /* 8c0120ae  jsr @r3; 8c0120b0  add #112,r4 */
    r4 += 112u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c0612ccu, &a);
    fr0 = u2f(r0);
    /* 8c0120b2  mov #12,r0 */
    /* 8c0120b4  mov r15,r5 */
    /* 8c0120b6  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0xcu);
    /* 8c0120b8  mov #12,r0 */
    r0 = 0xcu;
    /* 8c0120ba  mov r15,r4 */
    r4 = r15;
    /* 8c0120bc  add #112,r5 */
    r5 = r15 + 112u;
    /* 8c0120be  fdiv fr3,fr0 */
    fr0 = fr0 / fr3;
    /* 8c0120c0  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c0120c2  mova @(0x8c0121d0),r0 */
    /* 8c0120c4  fmov.s @r0,fr3 */
    /* 8c0120c6  mov #16,r0 */
    /* 8c0120c8  fmov.s @(r0,r15),fr4 */
    /* 8c0120ca  fmul fr3,fr0 */
    /* 8c0120cc  fsub fr0,fr4 */
    fr4 = rdf32(r15 + 0x10u) - (fr0 * rdf32(0x8c0121d0u));
    /* 8c0120ce  bsr 0x8c01160c; 8c0120d0  add #112,r4 */
    r4 += 112u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c01160cu, &a);
    /* 8c0120d2  mov.w @(0x8c0121b6),r5 */
    /* 8c0120d4  mov r15,r6 */
    /* 8c0120d6  mov.l @(0x8c0121d4),r2 */
    /* 8c0120d8  mov r15,r4 */
    r4 = r15;
    /* 8c0120da  add #112,r6 */
    r6 = r15 + 112u;
    /* 8c0120dc  add r15,r5 */
    r5 = 0xbcu + r15;
    /* 8c0120de  jsr @r2; 8c0120e0  add #112,r4 */
    r4 += 112u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c062d5au, &a);
    r12 = sh4_r(12);
    /* 8c0120e2  mov.w @(0x8c0121b8),r0 */
    /* 8c0120e4  mov r15,r4 */
    r4 = r15;
    /* 8c0120e6  mov.l @(8,r15),r13 */
    /* 8c0120e8  mov.l @(r0,r13),r13 */
    r13 = rd32(rd32(r15 + 8u) + 0x108u);
    /* 8c0120ea  mov #28,r0 */
    /* 8c0120ec  fmov.s @(r0,r12),fr6 */
    fr6 = rdf32(r12 + 0x1cu);
    /* 8c0120ee  mov #16,r0 */
    /* 8c0120f0  fmov.s @(r0,r12),fr5 */
    fr5 = rdf32(r12 + 0x10u);
    /* 8c0120f2  mov #4,r0 */
    /* 8c0120f4  fmov.s @(r0,r12),fr4 */
    fr4 = rdf32(r12 + 0x4u);
    /* 8c0120f6  bsr 0x8c0115fe; 8c0120f8  add #28,r4 */
    r4 += 28u;
    sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    r0 = tc_call(0x8c0115feu, &a);
    /* 8c0120fa  mov.l @(0x8c0121d8),r2 */
    /* 8c0120fc  mov r15,r5 */
    /* 8c0120fe  mov r15,r4 */
    r4 = r15;
    /* 8c012100  add #28,r5 */
    r5 = r15 + 28u;
    /* 8c012102  jsr @r2; 8c012104  add #76,r4 */
    r4 += 76u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c062310u, &a);
    /* 8c012106  mov.w @(0x8c0121ba),r0 */
    /* 8c012108  mov r15,r4 */
    r4 = r15;
    /* 8c01210a  fmov.s @(r0,r15),fr6 */
    fr6 = rdf32(r15 + 0xdcu);
    /* 8c01210c  mov.w @(0x8c0121bc),r0 */
    /* 8c01210e  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0xd0u);
    /* 8c012110  mov.w @(0x8c0121be),r0 */
    /* 8c012112  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0xc4u);
    /* 8c012114  bsr 0x8c0115fe; 8c012116  add #28,r4 */
    r4 += 28u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    r0 = tc_call(0x8c0115feu, &a);
    /* 8c012118  mov r15,r6 */
    /* 8c01211a  mov r15,r5 */
    /* 8c01211c  mov r15,r7 */
    /* 8c01211e  add #4,r5 */
    r5 = r15 + 4u;
    /* 8c012120  add #76,r7 */
    r7 = r15 + 76u;
    /* 8c012122  add #28,r6 */
    r6 = r15 + 28u;
    /* 8c012124  bsr 0x8c012664; 8c012126  mov r15,r4 */
    r4 = r15;
    a.r[0] = r15;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c012664u, &a);
    r8 = sh4_r(8); r12 = sh4_r(12);
    /* 8c012128  mov #24,r0 */
    /* 8c01212a  mov.w @(0x8c0121c0),r4 */
    r4 = 0xccu;
    /* 8c01212c  fmov.s @(r0,r12),fr6 */
    fr6 = rdf32(r12 + 0x18u);
    /* 8c01212e  mov #12,r0 */
    /* 8c012130  mov.l @(0x8c0121dc),r3 */
    /* 8c012132  fmov.s @(r0,r12),fr5 */
    fr5 = rdf32(r12 + 0xcu);
    /* 8c012134  fmov.s @r12,fr4 */
    fr4 = rdf32(r12);
    /* 8c012136  jsr @r3; 8c012138  add r8,r4 */
    r4 += r8;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    r0 = tc_call(0x8c061394u, &a);
    fr0 = u2f(r0);
    r8 = sh4_r(8); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c01213a  mova @(0x8c0121e0),r0 */
    /* 8c01213c  fmov fr0,fr4 */
    /* 8c01213e  fmov.s @r0,fr3 */
    /* 8c012140  mov.w @(0x8c0121c2),r0 */
    /* 8c012142  fneg fr4 */
    /* 8c012144  fmov.s @(r0,r13),fr2 */
    /* 8c012146  fmul fr3,fr2 */
    /* 8c012148  fdiv fr2,fr4 */
    fr4 = (-fr0) / (rdf32(r13 + 0x12cu) * rdf32(0x8c0121e0u));
    /* 8c01214a  fldi1 fr2 */
    /* 8c01214c  fcmp/gt fr2,fr4 */
    /* 8c01214e  bf 0x8c012158 */
    if (fr4 > (1.0f)) {
        /* 8c012150  mova @(0x8c0121e4),r0 */
        /* 8c012152  fmov.s @r0,fr1 */
        fr1 = rdf32(0x8c0121e4u);
        /* 8c012154  bra 0x8c012164; 8c012156  fmul fr1,fr4 */
        fr4 = fr4 * fr1;
    } else {
        /* 8c012158  mova @(0x8c0121e4),r0 */
        /* 8c01215a  fldi1 fr1 */
        /* 8c01215c  fmov.s @r0,fr3 */
        /* 8c01215e  fneg fr1 */
        /* 8c012160  fcmp/gt fr4,fr1 */
        /* 8c012162  fmul fr3,fr4 */
        fr4 = fr4 * rdf32(0x8c0121e4u);
    }
    /* 8c012164  mov.w @(0x8c0121c4),r0 */
    /* 8c012166  fmov fr4,fr2 */
    fr2 = fr4;
    /* 8c012168  mov.l @(r0,r11),r3 */
    r3 = rd32(r11 + 0x1b8u);
    /* 8c01216a  mova @(0x8c0121e8),r0 */
    /* 8c01216c  fmov.s @r0,fr0 */
    fr0 = rdf32(0x8c0121e8u);
    /* 8c01216e  lds r3,fpul */
    fpul = r3;
    /* 8c012170  mov.w @(0x8c0121c4),r0 */
    /* 8c012172  mov.w @(0x8c0121c0),r4 */
    r4 = 0xccu;
    /* 8c012174  float fpul,fr3 */
    /* 8c012176  fsub fr4,fr3 */
    /* 8c012178  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, (((f32)(s32)fpul) - fr4), fr2);
    /* 8c01217a  fmov fr2,fr4 */
    /* 8c01217c  ftrc fr4,fpul */
    fpul = (u32)sh4_ftrc(fr2);
    /* 8c01217e  sts fpul,r3 */
    /* 8c012180  mov.l r3,@(r0,r11) */
    wr32(r11 + 0x1b8u, fpul);
    /* 8c012182  mov #28,r0 */
    /* 8c012184  fmov.s @(r0,r12),fr6 */
    fr6 = rdf32(r12 + 0x1cu);
    /* 8c012186  mov #16,r0 */
    /* 8c012188  fmov.s @(r0,r12),fr5 */
    fr5 = rdf32(r12 + 0x10u);
    /* 8c01218a  mov #4,r0 */
    /* 8c01218c  mov.l @(0x8c0121dc),r3 */
    /* 8c01218e  fmov.s @(r0,r12),fr4 */
    fr4 = rdf32(r12 + 0x4u);
    /* 8c012190  jsr @r3; 8c012192  add r8,r4 */
    r4 += r8;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    r0 = tc_call(0x8c061394u, &a);
    fr0 = u2f(r0);
    r11 = sh4_r(11); r13 = sh4_r(13);
    /* 8c012194  mova @(0x8c0121e0),r0 */
    /* 8c012196  fmov fr0,fr4 */
    /* 8c012198  fmov.s @r0,fr3 */
    /* 8c01219a  mov.w @(0x8c0121c6),r0 */
    /* 8c01219c  fneg fr4 */
    /* 8c01219e  fmov.s @(r0,r13),fr2 */
    /* 8c0121a0  fmul fr3,fr2 */
    /* 8c0121a2  fdiv fr2,fr4 */
    fr4 = (-fr0) / (rdf32(r13 + 0x128u) * rdf32(0x8c0121e0u));
    /* 8c0121a4  fldi1 fr2 */
    /* 8c0121a6  fcmp/gt fr2,fr4 */
    /* 8c0121a8  bf 0x8c0121ec */
    if (fr4 > (1.0f)) {
        /* 8c0121aa  mova @(0x8c0121e4),r0 */
        /* 8c0121ac  fmov.s @r0,fr1 */
        fr1 = rdf32(0x8c0121e4u);
        /* 8c0121ae  bra 0x8c0121f8; 8c0121b0  fmul fr1,fr4 */
        fr4 = fr4 * fr1;
    } else {
        /* 8c0121ec  mova @(0x8c012350),r0 */
        /* 8c0121ee  fldi1 fr1 */
        /* 8c0121f0  fmov.s @r0,fr3 */
        /* 8c0121f2  fneg fr1 */
        /* 8c0121f4  fcmp/gt fr4,fr1 */
        /* 8c0121f6  fmul fr3,fr4 */
        fr4 = fr4 * rdf32(0x8c012350u);
    }
    /* 8c0121f8  mov.w @(0x8c01233e),r0 */
    /* 8c0121fa  mov r15,r5 */
    /* 8c0121fc  fmov fr4,fr2 */
    fr2 = fr4;
    /* 8c0121fe  add #76,r5 */
    r5 = r15 + 76u;
    /* 8c012200  mov.l @(r0,r11),r3 */
    r3 = rd32(r11 + 0x1bcu);
    /* 8c012202  mova @(0x8c012354),r0 */
    /* 8c012204  fmov.s @r0,fr0 */
    fr0 = rdf32(0x8c012354u);
    /* 8c012206  lds r3,fpul */
    fpul = r3;
    /* 8c012208  mov.w @(0x8c01233e),r0 */
    /* 8c01220a  mov.w @(0x8c012340),r4 */
    r4 = 0xbcu;
    /* 8c01220c  float fpul,fr3 */
    /* 8c01220e  fsub fr4,fr3 */
    /* 8c012210  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, (((f32)(s32)fpul) - fr4), fr2);
    /* 8c012212  fmov fr2,fr4 */
    /* 8c012214  ftrc fr4,fpul */
    fpul = (u32)sh4_ftrc(fr2);
    /* 8c012216  sts fpul,r3 */
    /* 8c012218  mov.l r3,@(r0,r11) */
    wr32(r11 + 0x1bcu, fpul);
    /* 8c01221a  add #-4,r0 */
    /* 8c01221c  mov.l @r15,r2 */
    r2 = rd32(r15);
    /* 8c01221e  mov.l @(r0,r11),r3 */
    r3 = rd32(r11 + 0x1b8u);
    /* 8c012220  mov.w @(0x8c01233e),r0 */
    /* 8c012222  add r3,r2 */
    r2 += r3;
    /* 8c012224  mov.l r2,@r15 */
    wr32(r15, r2);
    /* 8c012226  mov.l @(4,r15),r1 */
    r1 = rd32(r15 + 4u);
    /* 8c012228  mov.l @(r0,r11),r3 */
    r3 = rd32(r11 + 0x1bcu);
    /* 8c01222a  add r3,r1 */
    r1 += r3;
    /* 8c01222c  mov.l r1,@(4,r15) */
    wr32(r15 + 4u, r1);
    /* 8c01222e  mov r1,r7 */
    /* 8c012230  mov.l @r15,r6 */
    r6 = rd32(r15);
    /* 8c012232  bsr 0x8c011694; 8c012234  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r1;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c011694u, &a);
    r11 = sh4_r(11);
    /* 8c012236  mova @(0x8c012358),r0 */
    /* 8c012238  mov.l @r15,r2 */
    r2 = rd32(r15);
    /* 8c01223a  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c012358u);
    /* 8c01223c  mov r15,r5 */
    /* 8c01223e  mov.w @(0x8c012342),r0 */
    /* 8c012240  add #76,r5 */
    r5 = r15 + 76u;
    /* 8c012242  mov r15,r4 */
    r4 = r15;
    /* 8c012244  mov.l @(r0,r11),r3 */
    /* 8c012246  mov.w @(0x8c01233e),r0 */
    /* 8c012248  lds r3,fpul */
    /* 8c01224a  float fpul,fr3 */
    /* 8c01224c  fmul fr4,fr3 */
    /* 8c01224e  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc((((f32)(s32)rd32(r11 + 0x1b8u)) * fr4));
    /* 8c012250  sts fpul,r3 */
    r3 = fpul;
    /* 8c012252  add r3,r2 */
    r2 += r3;
    /* 8c012254  mov.l r2,@r15 */
    wr32(r15, r2);
    /* 8c012256  mov.l @(r0,r11),r3 */
    r3 = rd32(r11 + 0x1bcu);
    /* 8c012258  mov.l @(4,r15),r2 */
    r2 = rd32(r15 + 4u);
    /* 8c01225a  lds r3,fpul */
    /* 8c01225c  float fpul,fr3 */
    /* 8c01225e  fmul fr4,fr3 */
    /* 8c012260  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc((((f32)(s32)r3) * fr4));
    /* 8c012262  sts fpul,r3 */
    r3 = fpul;
    /* 8c012264  add r3,r2 */
    r2 += r3;
    /* 8c012266  mov.l r2,@(4,r15) */
    wr32(r15 + 4u, r2);
    /* 8c012268  mov r2,r7 */
    /* 8c01226a  mov.l @r15,r6 */
    r6 = rd32(r15);
    /* 8c01226c  bsr 0x8c011694; 8c01226e  add #40,r4 */
    r4 += 40u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r2;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c011694u, &a);
    /* 8c012270  mov r15,r5 */
    /* 8c012272  mov.l @(0x8c01235c),r2 */
    /* 8c012274  mov r15,r6 */
    /* 8c012276  mov r15,r4 */
    r4 = r15;
    /* 8c012278  add #112,r6 */
    r6 = r15 + 112u;
    /* 8c01227a  add #40,r5 */
    r5 = r15 + 40u;
    /* 8c01227c  jsr @r2; 8c01227e  add #112,r4 */
    r4 += 112u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c062d38u, &a);
    r12 = sh4_r(12);
    /* 8c012280  mov r15,r5 */
    /* 8c012282  mov.w @(0x8c012344),r4 */
    r4 = 0xe0u;
    /* 8c012284  mov r12,r6 */
    /* 8c012286  add #112,r5 */
    r5 = r15 + 112u;
    /* 8c012288  add #36,r6 */
    r6 = r12 + 36u;
    /* 8c01228a  bsr 0x8c011626; 8c01228c  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c011626u, &a);
    r10 = sh4_r(10); r11 = sh4_r(11);
    /* 8c01228e  mov.w @(0x8c012340),r2 */
    /* 8c012290  mov r15,r4 */
    r4 = r15;
    /* 8c012292  mov.w @(0x8c012346),r3 */
    /* 8c012294  mov r10,r5 */
    /* 8c012296  add r15,r2 */
    r2 = 0xbcu + r15;
    /* 8c012298  mov.l @r2,r1 */
    r1 = rd32(r2);
    /* 8c01229a  add r11,r3 */
    r3 = 0x184u + r11;
    /* 8c01229c  mov.l @(4,r2),r0 */
    r0 = rd32(r2 + 4u);
    /* 8c01229e  mov.l r1,@r3 */
    wr32(r3, r1);
    /* 8c0122a0  mov.l r0,@(4,r3) */
    wr32(r3 + 4u, r0);
    /* 8c0122a2  mov.l @(12,r2),r0 */
    r0 = rd32(r2 + 12u);
    /* 8c0122a4  mov.l @(8,r2),r1 */
    /* 8c0122a6  mov.l r1,@(8,r3) */
    wr32(r3 + 8u, rd32(r2 + 8u));
    /* 8c0122a8  mov.l r0,@(12,r3) */
    wr32(r3 + 12u, r0);
    /* 8c0122aa  mov.l @(20,r2),r0 */
    r0 = rd32(r2 + 20u);
    /* 8c0122ac  mov.l @(16,r2),r1 */
    /* 8c0122ae  mov.l r1,@(16,r3) */
    wr32(r3 + 16u, rd32(r2 + 16u));
    /* 8c0122b0  mov.l r0,@(20,r3) */
    wr32(r3 + 20u, r0);
    /* 8c0122b2  mov.l @(28,r2),r0 */
    r0 = rd32(r2 + 28u);
    /* 8c0122b4  mov.l @(24,r2),r1 */
    /* 8c0122b6  mov.l r1,@(24,r3) */
    wr32(r3 + 24u, rd32(r2 + 24u));
    /* 8c0122b8  mov.l r0,@(28,r3) */
    wr32(r3 + 28u, r0);
    /* 8c0122ba  mov.l @(36,r2),r0 */
    r0 = rd32(r2 + 36u);
    /* 8c0122bc  mov.l @(32,r2),r1 */
    /* 8c0122be  mov.l r1,@(32,r3) */
    wr32(r3 + 32u, rd32(r2 + 32u));
    /* 8c0122c0  mov.l r0,@(36,r3) */
    wr32(r3 + 36u, r0);
    /* 8c0122c2  mov.l @(44,r2),r0 */
    r0 = rd32(r2 + 44u);
    /* 8c0122c4  mov.l @(40,r2),r1 */
    /* 8c0122c6  mov.l r1,@(40,r3) */
    wr32(r3 + 40u, rd32(r2 + 40u));
    /* 8c0122c8  mov.l r0,@(44,r3) */
    wr32(r3 + 44u, r0);
    /* 8c0122ca  mov.l @(0x8c012360),r3 */
    /* 8c0122cc  jsr @r3; 8c0122ce  add #124,r4 */
    r4 += 124u;
    a.r[0] = r4;
    a.r[1] = r10;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c062cecu, &a);
    /* 8c0122d0  mov.w @(0x8c012340),r5 */
    /* 8c0122d2  mov r15,r6 */
    /* 8c0122d4  mov.w @(0x8c012340),r4 */
    r4 = 0xbcu;
    /* 8c0122d6  add #124,r6 */
    r6 = r15 + 124u;
    /* 8c0122d8  mov.l @(0x8c012364),r2 */
    /* 8c0122da  add r15,r5 */
    r5 = 0xbcu + r15;
    /* 8c0122dc  jsr @r2; 8c0122de  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c06161cu, &a);
    r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12);
    /* 8c0122e0  mov.w @(0x8c012348),r0 */
    /* 8c0122e2  mov.l @(r0,r11),r3 */
    /* 8c0122e4  tst r3,r3 */
    /* 8c0122e6  bf 0x8c0122f0 */
    /* 8c0122e8  mov.w @(0x8c01234a),r0 */
    /* 8c0122ea  mov.l @(r0,r9),r3 */
    /* 8c0122ec  tst r3,r3 */
    /* 8c0122ee  bt 0x8c012302 */
    if (rd32(r11 + 0x23cu) != 0 || rd32(r9 + 0x2b8u) != 0) {
        /* 8c0122f0  mova @(0x8c012368),r0 */
        /* 8c0122f2  mov.w @(0x8c012340),r4 */
        r4 = 0xbcu;
        /* 8c0122f4  mov.l @(0x8c01236c),r3 */
        /* 8c0122f6  mov.l @(24,r15),r5 */
        r5 = rd32(r15 + 24u);
        /* 8c0122f8  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c012368u);
        /* 8c0122fa  jsr @r3; 8c0122fc  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = 0;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c012a6eu, &a);
        /* 8c0122fe  bra 0x8c012322; 8c012300  nop */
    } else {
        /* 8c012302  mov #28,r0 */
        /* 8c012304  mov r15,r4 */
        r4 = r15;
        /* 8c012306  fmov.s @(r0,r12),fr6 */
        fr6 = rdf32(r12 + 0x1cu);
        /* 8c012308  mov #16,r0 */
        /* 8c01230a  fmov.s @(r0,r12),fr5 */
        fr5 = rdf32(r12 + 0x10u);
        /* 8c01230c  mov #4,r0 */
        /* 8c01230e  fmov.s @(r0,r12),fr4 */
        fr4 = rdf32(r12 + 0x4u);
        /* 8c012310  bsr 0x8c0115fe; 8c012312  add #100,r4 */
        r4 += 100u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = 0;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        r0 = tc_call(0x8c0115feu, &a);
        /* 8c012314  mova @(0x8c012370),r0 */
        /* 8c012316  mov.w @(0x8c012344),r4 */
        r4 = 0xe0u;
        /* 8c012318  mov r15,r5 */
        /* 8c01231a  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c012370u);
        /* 8c01231c  add #100,r5 */
        r5 = r15 + 100u;
        /* 8c01231e  bsr 0x8c011666; 8c012320  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = 0;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c011666u, &a);
    }
    /* 8c012322  mov.l @(0x8c012374),r2 */
    /* 8c012324  mov.w @(0x8c012340),r4 */
    r4 = 0xbcu;
    /* 8c012326  jsr @r2; 8c012328  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c0610f6u, &a);
    /* 8c01232a  mov.w @(0x8c01234c),r1 */
    /* 8c01232c  add r1,r15 */
    r15 += 0xa0u;
    /* 8c01232e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c012330  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c012332  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c012334  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c012336  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c012338  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c01233a  rts; 8c01233c  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
