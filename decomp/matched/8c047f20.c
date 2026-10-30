#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
/* A denormal as the SH-4's FPU reads it (FPSCR.DN=1): a signed zero. */
static f32 f_dn(f32 x) { u32 u = f2u(x); return (u & 0x7f800000u) ? x : u2f(u & 0x80000000u); }

void fn_8c047f20(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0, fl_ = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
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
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;
    fr7 = param_fr7;
    fr8 = param_fr8;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fl_; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c047f20  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c047f22  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c047f24  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c047f26  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c047f28  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c047f2a  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c047f2c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c047f2e  mov.w @(0x8c048028),r0 */
    /* 8c047f30  add r0,r15 */
    r15 += 0xffffff7cu;
    /* 8c047f32  mov #8,r0 */
    r0 = 0x8u;
    /* 8c047f34  mov.l @(0x8c048030),r3 */
    /* 8c047f36  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c047f38  mov #52,r0 */
    r0 = 0x34u;
    /* 8c047f3a  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c047f3c  mov #16,r0 */
    r0 = 0x10u;
    /* 8c047f3e  fmov.s fr6,@(r0,r15) */
    wrf32(r0 + r15, fr6);
    /* 8c047f40  mov #36,r0 */
    r0 = 0x24u;
    /* 8c047f42  fmov.s fr7,@(r0,r15) */
    wrf32(r0 + r15, fr7);
    /* 8c047f44  mov #1,r2 */
    /* 8c047f46  mov.l @(0x8c048034),r1 */
    /* 8c047f48  mov #0,r12 */
    r12 = 0x0u;
    /* 8c047f4a  fmov.s fr8,@r15 */
    wrf32(r15, fr8);
    /* 8c047f4c  mov.l r4,@(28,r15) */
    wr32(r15 + 28u, r4);
    /* 8c047f4e  mov.l r12,@r3 */
    wr32(0x8c0a730cu, 0x0u);
    /* 8c047f50  mov.l r2,@r1 */
    wr32(0x8c0d8424u, 0x1u);
    /* 8c047f52  mov.l @(28,r15),r0 */
    /* 8c047f54  tst r0,r0 */
    /* 8c047f56  bf 0x8c047f5c */
    if (rd32(r15 + 28u) != 0) {
        /* 8c047f5c  mov.l @(0x8c048038),r3 */
        /* 8c047f5e  jsr @r3; 8c047f60  mov.l @(28,r15),r4 */
        r4 = rd32(r15 + 28u);
        sh4_set_r(4, r4); sh4_set_r(12, r12);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c068320u, &a);
        r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
        /* 8c047f62  mov.w @(0x8c04802a),r4 */
        r4 = 0xc17u;
        /* 8c047f64  cmp/ge r4,r0 */
        t = (s32)r0 >= (s32)0xc17u;
        /* 8c047f66  bf/s 0x8c047f6c; 8c047f68  mov.l r0,@(32,r15) */
        wr32(r15 + 32u, r0);
        if (t) {
            /* 8c047f6a  mov.l r4,@(32,r15) */
            wr32(r15 + 32u, r4);
        }
        /* 8c047f6c  mov #8,r0 */
        /* 8c047f6e  mov r15,r3 */
        /* 8c047f70  mov r15,r2 */
        /* 8c047f72  add #69,r2 */
        r2 = r15 + 69u;
        /* 8c047f74  add #68,r3 */
        /* 8c047f76  mov.l @(0x8c048044),r1 */
        /* 8c047f78  mov.l r3,@(48,r15) */
        wr32(r15 + 48u, (r15 + 68u));
        /* 8c047f7a  mov.l r2,@(44,r15) */
        wr32(r15 + 44u, r2);
        /* 8c047f7c  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x8u);
        /* 8c047f7e  mov #16,r0 */
        /* 8c047f80  fmov.s @(r0,r15),fr3 */
        /* 8c047f82  mova @(0x8c04803c),r0 */
        /* 8c047f84  mov.l @(0x8c048040),r3 */
        /* 8c047f86  fsub fr0,fr3 */
        /* 8c047f88  fmov fr3,fr2 */
        fr2 = (rdf32(r15 + 0x10u) - fr0);
        /* 8c047f8a  fmov fr0,fr3 */
        fr3 = fr0;
        /* 8c047f8c  fmov.s @r0,fr0 */
        fr0 = rdf32(0x8c04803cu);
        /* 8c047f8e  mov #40,r0 */
        r0 = 0x28u;
        /* 8c047f90  fmac fr0,fr2,fr3 */
        fr3 = sh4_fmac(fr0, fr2, fr3);
        /* 8c047f92  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c047f94  mov.l @(32,r15),r2 */
        /* 8c047f96  add r3,r2 */
        /* 8c047f98  mov.l r2,@(60,r15) */
        wr32(r15 + 60u, (rd32(r15 + 32u) + 0x8c0d8428u));
        /* 8c047f9a  mov.l r1,@(56,r15) */
        wr32(r15 + 56u, 0x8c0d64d4u);
        for (;;) {
            /* 8c047f9c  mov #64,r0 */
            /* 8c047f9e  mov.w @(0x8c04802c),r8 */
            r8 = 0xffffe700u;
            /* 8c047fa0  mov #1,r3 */
            /* 8c047fa2  mov.l @(0x8c04804c),r2 */
            /* 8c047fa4  mov.l r3,@(r0,r15) */
            wr32(r15 + 0x40u, 0x1u);
            /* 8c047fa6  mov.l @(0x8c048048),r3 */
            r3 = 0x8c0a5a64u;
            /* 8c047fa8  fmov.s @r15,fr4 */
            fr4 = rdf32(r15);
            /* 8c047faa  fldi0 fr6 */
            fr6 = 0.0f;
            /* 8c047fac  fldi0 fr5 */
            fr5 = 0.0f;
            /* 8c047fae  jsr @r2; 8c047fb0  mov.l @r3,r4 */
            r4 = rd32(r3);
            sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            r0 = tc_call(0x8c052568u, &a);
            r5 = sh4_r(5); r7 = sh4_r(7);
            /* 8c047fb2  mov #8,r0 */
            /* 8c047fb4  mov.l @(0x8c048040),r4 */
            r4 = 0x8c0d8428u;
            /* 8c047fb6  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x8u);
            /* 8c047fb8  mov #12,r0 */
            r0 = 0xcu;
            /* 8c047fba  mov.l @(0x8c048050),r3 */
            /* 8c047fbc  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c047fbe  mov #52,r0 */
            /* 8c047fc0  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x34u);
            /* 8c047fc2  mov #4,r0 */
            r0 = 0x4u;
            /* 8c047fc4  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c047fc6  mov.l @(32,r15),r6 */
            r6 = rd32(r15 + 32u);
            /* 8c047fc8  jsr @r3; 8c047fca  mov.l @(28,r15),r5 */
            r5 = rd32(r15 + 28u);
            sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6);
            a.r[0] = 0x8c0d8428u;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            r0 = tc_call(0x8c04efa8u, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r8 = sh4_r(8); r10 = sh4_r(10); r12 = sh4_r(12);
            /* 8c047fcc  mov #8,r0 */
            /* 8c047fce  mov.l @(0x8c048040),r13 */
            r13 = 0x8c0d8428u;
            /* 8c047fd0  mov.l @(60,r15),r2 */
            r2 = rd32(r15 + 60u);
            /* 8c047fd2  mov r12,r11 */
            r11 = r12;
            /* 8c047fd4  mov.b r12,@r2 */
            wr8(r2, (u8)r12);
            /* 8c047fd6  mov.l @(56,r15),r3 */
            r3 = rd32(r15 + 56u);
            /* 8c047fd8  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x8u);
            /* 8c047fda  fmov.s fr3,@r3 */
            wrf32(r3, fr3);
            /* 8c047fdc  mov.b @r13,r3 */
            /* 8c047fde  tst r3,r3 */
            t = (u32)(s32)(s8)rd8(0x8c0d8428u) == 0;
            /* 8c047fe0  bf/s 0x8c047fe8; 8c047fe2  mov r12,r9 */
            r9 = r12;
            do {
                if (!t) {
                    for (;;) {
                        /* 8c047fe8  mov r11,r3 */
                        /* 8c047fea  shll2 r3 */
                        /* 8c047fec  mov r11,r2 */
                        /* 8c047fee  mov.l @(0x8c048054),r0 */
                        /* 8c047ff0  add r2,r3 */
                        /* 8c047ff2  mov r15,r6 */
                        /* 8c047ff4  shll2 r3 */
                        /* 8c047ff6  mov.l r13,@(r0,r3) */
                        wr32((((r11 << 2) + r11) << 2) + 0x8c0d64dcu, r13);
                        /* 8c047ff8  add #68,r6 */
                        r6 = r15 + 68u;
                        /* 8c047ffa  mov.b @r13,r3 */
                        /* 8c047ffc  tst r3,r3 */
                        t = (u32)(s32)(s8)rd8(r13) == 0;
                        /* 8c047ffe  bt/s 0x8c04806c; 8c048000  mov r12,r4 */
                        r4 = r12;
                        if (!t) {
                            for (;;) {
                                /* 8c048002  mov.b @r13,r3 */
                                /* 8c048004  mov #32,r2 */
                                /* 8c048006  extu.b r3,r3 */
                                r3 = (u32)(s32)(s8)rd8(r13) & 0xffu;
                                /* 8c048008  cmp/gt r2,r3 */
                                /* 8c04800a  bt 0x8c048058 */
                                if ((s32)r3 > (s32)0x20u) {
                                    /* 8c048058  mov.b @r13+,r3 */
                                    r3 = (u32)(s32)(s8)rd8(r13);
                                    /* 8c04805a  mov #63,r2 */
                                    /* 8c04805c  add #1,r4 */
                                    /* 8c048060  mov.b r3,@r6 */
                                    wr8(r6, (u8)r3);
                                    /* 8c048062  bt/s 0x8c04806c; 8c048064  add #1,r6 */
                                    r6 += 1u;
                                    r13 += 1u;
                                    r4 += 1u;
                                    /* 8c04805e  cmp/ge r2,r4 */
                                    t = (s32)r4 >= (s32)0x3fu;
                                    /* 8c048066  mov.b @r13,r3 */
                                    /* 8c048068  tst r3,r3 */
                                    /* 8c04806a  bf 0x8c048002 */
                                    if (t || (u32)(s32)(s8)rd8(r13) == 0) break;
                                } else {
                                    /* 8c04800c  bra 0x8c048014; 8c04800e  nop */
                                    for (;;) {
                                        /* 8c048014  mov.b @r13,r5 */
                                        r5 = (u32)(s32)(s8)rd8(r13);
                                        /* 8c048016  mov #32,r2 */
                                        /* 8c048018  extu.b r5,r3 */
                                        /* 8c04801a  cmp/gt r2,r3 */
                                        /* 8c04801c  bt 0x8c04806c */
                                        if ((s32)(r5 & 0xffu) > (s32)0x20u) {
                                            fl_ = 1u;
                                            break;
                                        }
                                        /* 8c04801e  extu.b r5,r1 */
                                        /* 8c048020  tst r1,r1 */
                                        /* 8c048022  bf 0x8c048010 */
                                        if ((r5 & 0xffu) == 0) {
                                            /* 8c048024  bra 0x8c04806c; 8c048026  nop */
                                            fl_ = 1u;
                                            break;
                                        }
                                        /* 8c048010  mov.b r12,@r13 */
                                        wr8(r13, (u8)r12);
                                        /* 8c048012  add #1,r13 */
                                        r13 += 1u;
                                    }
                                    if (fl_ == 1u) {
                                        fl_ = 0u;
                                        break;
                                    }
                                }
                            }
                        }
                        /* 8c04806c  tst r4,r4 */
                        t = r4 == 0;
                        /* 8c04806e  bf/s 0x8c048076; 8c048070  mov.b r12,@r6 */
                        wr8(r6, (u8)r12);
                        if (!t) {
                            /* 8c048076  mova @(0x8c048124),r0 */
                            /* 8c048078  fmov.s @r15,fr2 */
                            fr2 = rdf32(r15);
                            /* 8c04807a  fmov.s @r0,fr3 */
                            fr3 = rdf32(0x8c048124u);
                            /* 8c04807c  mov #20,r0 */
                            r0 = 0x14u;
                            /* 8c04807e  mov.l @(48,r15),r4 */
                            r4 = rd32(r15 + 48u);
                            /* 8c048080  fmul fr3,fr2 */
                            fr2 = fr2 * fr3;
                            /* 8c048082  mov.w @(0x8c04811a),r3 */
                            /* 8c048084  mov.b @r4,r4 */
                            r4 = (u32)(s32)(s8)rd8(r4);
                            /* 8c048086  extu.b r4,r10 */
                            r10 = r4 & 0xffu;
                            /* 8c048088  fmov.s fr2,@(r0,r15) */
                            wrf32(r0 + r15, fr2);
                            /* 8c04808a  mova @(0x8c048128),r0 */
                            /* 8c04808c  fmov.s @r15,fr0 */
                            fr0 = rdf32(r15);
                            /* 8c04808e  cmp/eq r3,r10 */
                            t = r10 == 0xa7u;
                            /* 8c048090  fmov.s @r0,fr1 */
                            fr1 = rdf32(0x8c048128u);
                            /* 8c048092  mov #24,r0 */
                            r0 = 0x18u;
                            /* 8c048094  fmul fr1,fr0 */
                            fr0 = fr0 * fr1;
                            /* 8c048096  bt/s 0x8c0480ae; 8c048098  fmov.s fr0,@(r0,r15) */
                            wrf32(r0 + r15, fr0);
                            /* 8c04809a  mov.w @(0x8c04811c),r1 */
                            /* 8c04809c  cmp/eq r1,r10 */
                            /* 8c04809e  bt 0x8c0480ae */
                            /* 8c0480a0  mov r10,r0 */
                            /* 8c0480a2  nop */
                            /* 8c0480a4  cmp/eq #64,r0 */
                            /* 8c0480a6  bt 0x8c0480ae */
                            /* 8c0480a8  mov.w @(0x8c04811e),r2 */
                            /* 8c0480aa  cmp/eq r2,r10 */
                            /* 8c0480ac  bf 0x8c048130 */
                            if (t || r10 == 0xb5u || r10 == 0x40u || r10 == 0xa4u) {
                                /* 8c0480ae  mov.l @(0x8c04812c),r3 */
                                /* 8c0480b0  mov #1,r2 */
                                /* 8c0480b2  mov.w @(0x8c04811c),r1 */
                                /* 8c0480b4  mov.w @(0x8c048120),r8 */
                                r8 = 0xffffe700u;
                                /* 8c0480b6  cmp/eq r1,r10 */
                                t = r10 == 0xb5u;
                                /* 8c0480b8  mov.l r2,@r3 */
                                wr32(0x8c0d8424u, 0x1u);
                                /* 8c0480ba  bf 0x8c0480c0 */
                                if (!t) {
                                    /* 8c0480c0  mov r10,r0 */
                                    /* 8c0480c2  nop */
                                    /* 8c0480c4  cmp/eq #64,r0 */
                                    /* 8c0480c6  bf 0x8c0480ca */
                                    if (r10 == 0x40u) {
                                        /* 8c0480c8  mov.w @(0x8c048122),r8 */
                                        r8 = 0xffffc833u;
                                    }
                                } else {
                                    /* 8c0480bc  bra 0x8c0480ca; 8c0480be  mov #-1,r8 */
                                    r8 = 0xffffffffu;
                                }
                                /* 8c0480ca  mov.l @(44,r15),r3 */
                                /* 8c0480cc  mov.b @r3,r2 */
                                r2 = (u32)(s32)(s8)rd8(rd32(r15 + 44u));
                                /* 8c0480ce  tst r2,r2 */
                                /* 8c0480d0  bt 0x8c0480d6 */
                                if (r2 == 0) {
                                    /* 8c0480d6  mov.w @(0x8c04811e),r2 */
                                    /* 8c0480d8  cmp/eq r2,r10 */
                                    t = r10 == 0xa4u;
                                    /* 8c0480da  bf/s 0x8c0480fa; 8c0480dc  mov r11,r9 */
                                    r9 = r11;
                                    if (!t) {
                                        /* 8c0480fa  mov #8,r0 */
                                        /* 8c0480fc  fmov.s @(r0,r15),fr3 */
                                        fr3 = rdf32(r15 + 0x8u);
                                        /* 8c0480fe  tst r11,r11 */
                                        t = r11 == 0;
                                        /* 8c048100  mov #12,r0 */
                                        r0 = 0xcu;
                                        /* 8c048102  bf/s 0x8c04810a; 8c048104  fmov.s fr3,@(r0,r15) */
                                        wrf32(r0 + r15, fr3);
                                        if (!t) {
                                            /* 8c04810a  mov #24,r0 */
                                            /* 8c04810c  fmov.s @(r0,r15),fr3 */
                                            fr3 = rdf32(r15 + 0x18u);
                                            /* 8c04810e  mov #4,r0 */
                                            /* 8c048110  fmov.s @(r0,r15),fr2 */
                                            fr2 = rdf32(r15 + 0x4u);
                                            /* 8c048112  mov #4,r0 */
                                            r0 = 0x4u;
                                            /* 8c048114  fadd fr3,fr2 */
                                            fr2 = fr2 + fr3;
                                            /* 8c048116  bra 0x8c04827a; 8c048118  fmov.s fr2,@(r0,r15) */
                                            wrf32(r0 + r15, fr2);
                                        } else {
                                            /* 8c048106  bra 0x8c04827a; 8c048108  nop */
                                        }
                                    } else {
                                        /* 8c0480de  mov #40,r0 */
                                        /* 8c0480e0  mov.l @(0x8c04812c),r3 */
                                        r3 = 0x8c0d8424u;
                                        /* 8c0480e2  fmov.s @(r0,r15),fr3 */
                                        fr3 = rdf32(r15 + 0x28u);
                                        /* 8c0480e4  mov #12,r0 */
                                        r0 = 0xcu;
                                        /* 8c0480e6  fmov.s fr3,@(r0,r15) */
                                        wrf32(r0 + r15, fr3);
                                        /* 8c0480e8  mov #20,r0 */
                                        /* 8c0480ea  fmov.s @(r0,r15),fr3 */
                                        fr3 = rdf32(r15 + 0x14u);
                                        /* 8c0480ec  mov #4,r0 */
                                        /* 8c0480ee  fmov.s @(r0,r15),fr2 */
                                        fr2 = rdf32(r15 + 0x4u);
                                        /* 8c0480f0  mov #4,r0 */
                                        r0 = 0x4u;
                                        /* 8c0480f2  fadd fr3,fr2 */
                                        fr2 = fr2 + fr3;
                                        /* 8c0480f4  fmov.s fr2,@(r0,r15) */
                                        wrf32(r0 + r15, fr2);
                                        /* 8c0480f6  bra 0x8c04827a; 8c0480f8  mov.l r12,@r3 */
                                        wr32(r3, r12);
                                    }
                                } else {
                                    /* 8c0480d2  bra 0x8c04827a; 8c0480d4  nop */
                                }
                            } else {
                                /* 8c048130  mov.l @(0x8c0481dc),r2 */
                                /* 8c048132  mov r15,r4 */
                                r4 = r15;
                                /* 8c048134  jsr @r2; 8c048136  add #68,r4 */
                                r4 += 68u;
                                sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(13, r13);
                                a.r[0] = r4;
                                a.r[1] = r5;
                                a.r[2] = r6;
                                a.r[3] = r7;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                a.fr[2] = 0;
                                r0 = tc_call(0x8c052e5au, &a);
                                fr0 = u2f(r0);
                                r4 = sh4_r(4); r5 = sh4_r(5); r7 = sh4_r(7); r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                /* 8c048138  mov #12,r0 */
                                /* 8c04813a  fmov fr0,fr4 */
                                fr4 = fr0;
                                /* 8c04813c  fmov.s @(r0,r15),fr3 */
                                fr3 = rdf32(r15 + 0xcu);
                                /* 8c04813e  mov #16,r0 */
                                /* 8c048140  fmov.s @(r0,r15),fr2 */
                                fr2 = rdf32(r15 + 0x10u);
                                /* 8c048142  fadd fr4,fr3 */
                                fr3 = fr3 + fr4;
                                /* 8c048144  mov.l @(0x8c0481e0),r6 */
                                r6 = 0x8c0d64d4u;
                                /* 8c048146  fcmp/gt fr2,fr3 */
                                /* 8c048148  bf 0x8c04823e */
                                if (fr3 > fr2) {
                                    /* 8c04814a  mov #4,r0 */
                                    /* 8c04814c  fmov.s @(r0,r15),fr3 */
                                    /* 8c04814e  mov #24,r0 */
                                    /* 8c048150  fmov.s @(r0,r15),fr1 */
                                    /* 8c048152  mov #36,r0 */
                                    /* 8c048154  fmov.s @(r0,r15),fr0 */
                                    /* 8c048156  fadd fr3,fr1 */
                                    /* 8c048158  fcmp/gt fr0,fr1 */
                                    /* 8c04815a  bt 0x8c048174 */
                                    if ((rdf32(r15 + 0x18u) + rdf32(r15 + 0x4u)) > rdf32(r15 + 0x24u)) {
                                        fl_ = 3u;
                                        break;
                                    }
                                    /* 8c04815c  mov r9,r2 */
                                    /* 8c04815e  shll2 r2 */
                                    /* 8c048160  mov r9,r3 */
                                    /* 8c048162  mov.l @(0x8c0481e0),r0 */
                                    /* 8c048164  add r3,r2 */
                                    /* 8c048166  shll2 r2 */
                                    /* 8c048168  fmov.s @(r0,r2),fr3 */
                                    /* 8c04816a  mov #16,r0 */
                                    /* 8c04816c  fmov.s @(r0,r15),fr2 */
                                    /* 8c04816e  fsub fr3,fr2 */
                                    fr2 = rdf32(r15 + 0x10u) - rdf32((((r9 << 2) + r9) << 2) + 0x8c0d64d4u);
                                    /* 8c048170  fcmp/gt fr2,fr4 */
                                    /* 8c048172  bf 0x8c048188 */
                                    if (fr4 > fr2) {
                                        fl_ = 3u;
                                        break;
                                    }
                                    /* 8c048188  mov.l @(0x8c0481e8),r3 */
                                    /* 8c04818a  mov.l @r3,r2 */
                                    /* 8c04818c  tst r2,r2 */
                                    /* 8c04818e  bt 0x8c048226 */
                                    if (rd32(0x8c0d8424u) != 0) {
                                        /* 8c048190  mov r9,r5 */
                                        /* 8c048192  mov r9,r2 */
                                        /* 8c048194  shll2 r5 */
                                        r5 = r9 << 2;
                                        /* 8c048196  mov r9,r4 */
                                        r4 = r9;
                                        /* 8c048198  add r2,r5 */
                                        r5 += r9;
                                        /* 8c04819a  cmp/ge r11,r4 */
                                        t = (s32)r9 >= (s32)r11;
                                        /* 8c04819c  shll2 r5 */
                                        r5 <<= 2;
                                        /* 8c04819e  fldi0 fr6 */
                                        fr6 = 0.0f;
                                        /* 8c0481a0  bt/s 0x8c0481b2; 8c0481a2  add r6,r5 */
                                        r5 += r6;
                                        if (!t) {
                                            do {
                                                /* 8c0481a4  mov #12,r0 */
                                                /* 8c0481a6  fmov.s @(r0,r5),fr3 */
                                                fr3 = rdf32(r5 + 0xcu);
                                                /* 8c0481a8  add #1,r4 */
                                                r4 += 1u;
                                                /* 8c0481aa  cmp/ge r11,r4 */
                                                t = (s32)r4 >= (s32)r11;
                                                /* 8c0481ac  fadd fr3,fr6 */
                                                fr6 = fr6 + fr3;
                                                /* 8c0481ae  bf/s 0x8c0481a4; 8c0481b0  add #20,r5 */
                                                r5 += 20u;
                                            } while (!t);
                                        }
                                        /* 8c0481b2  mov r11,r4 */
                                        /* 8c0481b4  sub r9,r4 */
                                        r4 = r11 - r9;
                                        /* 8c0481b6  dt r4 */
                                        r4 -= 1u; t = r4 == 0;
                                        /* 8c0481b8  bt 0x8c0481ec */
                                        if (t) {
                                            /* 8c0481ec  fldi0 fr5 */
                                            fr5 = 0.0f;
                                        } else {
                                            /* 8c0481ba  mov r9,r2 */
                                            /* 8c0481bc  shll2 r2 */
                                            /* 8c0481be  mov r9,r3 */
                                            /* 8c0481c0  add r3,r2 */
                                            /* 8c0481c2  shll2 r2 */
                                            r2 = ((r9 << 2) + r9) << 2;
                                            /* 8c0481c4  lds r4,fpul */
                                            fpul = r4;
                                            /* 8c0481c6  mov #16,r0 */
                                            /* 8c0481c8  add r6,r2 */
                                            r2 += r6;
                                            /* 8c0481ca  fmov.s @(r0,r15),fr2 */
                                            /* 8c0481cc  fmov.s @r2,fr3 */
                                            /* 8c0481ce  fsub fr3,fr2 */
                                            fr2 = rdf32(r15 + 0x10u) - rdf32(r2);
                                            /* 8c0481d0  float fpul,fr3 */
                                            fr3 = (f32)(s32)fpul;
                                            /* 8c0481d2  fsub fr6,fr2 */
                                            /* 8c0481d4  fmov fr2,fr5 */
                                            fr5 = (f_dn(fr2) - fr6);
                                            /* 8c0481d6  bra 0x8c0481ee; 8c0481d8  fdiv fr3,fr5 */
                                            fr5 = fr5 / fr3;
                                        }
                                        /* 8c0481ee  mov r9,r4 */
                                        /* 8c0481f0  add #1,r4 */
                                        r4 = r9 + 1u;
                                        /* 8c0481f2  mov r4,r5 */
                                        /* 8c0481f4  add #-1,r5 */
                                        r5 = r4 - 1u;
                                        /* 8c0481f6  mov r5,r3 */
                                        r3 = r5;
                                        /* 8c0481f8  shll2 r5 */
                                        r5 <<= 2;
                                        /* 8c0481fa  mov r4,r7 */
                                        /* 8c0481fc  add r3,r5 */
                                        r5 += r3;
                                        /* 8c0481fe  mov r4,r3 */
                                        /* 8c048200  shll2 r7 */
                                        /* 8c048202  add r3,r7 */
                                        r7 = (r4 << 2) + r4;
                                        /* 8c048204  cmp/ge r11,r4 */
                                        t = (s32)r4 >= (s32)r11;
                                        /* 8c048206  shll2 r5 */
                                        r5 <<= 2;
                                        /* 8c048208  shll2 r7 */
                                        r7 <<= 2;
                                        /* 8c04820a  add r6,r5 */
                                        r5 += r6;
                                        /* 8c04820c  bt/s 0x8c048226; 8c04820e  add r6,r7 */
                                        r7 += r6;
                                        if (!t) {
                                            do {
                                                /* 8c048210  mov #12,r0 */
                                                /* 8c048212  fmov.s @r5,fr2 */
                                                fr2 = rdf32(r5);
                                                /* 8c048214  fmov.s @(r0,r5),fr3 */
                                                fr3 = rdf32(r5 + 0xcu);
                                                /* 8c048216  add #1,r4 */
                                                r4 += 1u;
                                                /* 8c048218  cmp/ge r11,r4 */
                                                t = (s32)r4 >= (s32)r11;
                                                /* 8c04821a  add #20,r5 */
                                                r5 += 20u;
                                                /* 8c04821c  fadd fr3,fr2 */
                                                /* 8c04821e  fadd fr5,fr2 */
                                                fr2 = (fr2 + fr3) + fr5;
                                                /* 8c048220  fmov.s fr2,@r7 */
                                                wrf32(r7, fr2);
                                                /* 8c048222  bf/s 0x8c048210; 8c048224  add #20,r7 */
                                                r7 += 20u;
                                            } while (!t);
                                        }
                                    }
                                    /* 8c048226  mov #8,r0 */
                                    /* 8c048228  mov r11,r9 */
                                    r9 = r11;
                                    /* 8c04822a  fmov.s @(r0,r15),fr3 */
                                    fr3 = rdf32(r15 + 0x8u);
                                    /* 8c04822c  mov #12,r0 */
                                    r0 = 0xcu;
                                    /* 8c04822e  fmov.s fr3,@(r0,r15) */
                                    wrf32(r0 + r15, fr3);
                                    /* 8c048230  mov #20,r0 */
                                    /* 8c048232  fmov.s @(r0,r15),fr3 */
                                    fr3 = rdf32(r15 + 0x14u);
                                    /* 8c048234  mov #4,r0 */
                                    /* 8c048236  fmov.s @(r0,r15),fr2 */
                                    fr2 = rdf32(r15 + 0x4u);
                                    /* 8c048238  mov #4,r0 */
                                    r0 = 0x4u;
                                    /* 8c04823a  fadd fr3,fr2 */
                                    fr2 = fr2 + fr3;
                                    /* 8c04823c  fmov.s fr2,@(r0,r15) */
                                    wrf32(r0 + r15, fr2);
                                }
                                /* 8c04823e  mov r11,r4 */
                                /* 8c048240  shll2 r4 */
                                /* 8c048242  mov r11,r3 */
                                /* 8c048244  mov.l @(0x8c0482b0),r2 */
                                /* 8c048246  mov #12,r0 */
                                /* 8c048248  add r3,r4 */
                                r4 = (r11 << 2) + r11;
                                /* 8c04824a  fmov.s @(r0,r15),fr3 */
                                fr3 = rdf32(r15 + 0xcu);
                                /* 8c04824c  shll2 r4 */
                                r4 <<= 2;
                                /* 8c04824e  add r2,r4 */
                                r4 += 0x8c0d64d4u;
                                /* 8c048250  mov #4,r0 */
                                /* 8c048252  fmov.s fr3,@r4 */
                                wrf32(r4, fr3);
                                /* 8c048254  fmov.s @(r0,r15),fr3 */
                                fr3 = rdf32(r15 + 0x4u);
                                /* 8c048256  mov #4,r0 */
                                r0 = 0x4u;
                                /* 8c048258  add #1,r11 */
                                r11 += 1u;
                                /* 8c04825a  fmov.s fr3,@(r0,r4) */
                                wrf32(r0 + r4, fr3);
                                /* 8c04825c  mov #12,r0 */
                                r0 = 0xcu;
                                /* 8c04825e  fmov.s fr4,@(r0,r4) */
                                wrf32(r0 + r4, fr4);
                                /* 8c048260  mov #12,r0 */
                                /* 8c048262  mov.l r8,@(16,r4) */
                                wr32(r4 + 16u, r8);
                                /* 8c048264  fmov.s @(r0,r15),fr3 */
                                fr3 = rdf32(r15 + 0xcu);
                                /* 8c048266  mov #12,r0 */
                                r0 = 0xcu;
                                /* 8c048268  fadd fr4,fr3 */
                                fr3 = fr3 + fr4;
                                /* 8c04826a  fmov.s fr3,@(r0,r15) */
                                wrf32(r0 + r15, fr3);
                                /* 8c04826c  mova @(0x8c0482b4),r0 */
                                /* 8c04826e  fmov.s @r0,fr0 */
                                fr0 = rdf32(0x8c0482b4u);
                                /* 8c048270  mov #12,r0 */
                                r0 = 0xcu;
                                /* 8c048272  fmov.s @r15,fr2 */
                                /* 8c048274  fmov fr3,fr1 */
                                /* 8c048276  fmac fr0,fr2,fr1 */
                                fr1 = sh4_fmac(fr0, rdf32(r15), fr3);
                                /* 8c048278  fmov.s fr1,@(r0,r15) */
                                wrf32(r0 + r15, fr1);
                            }
                        } else {
                            /* 8c048072  bra 0x8c04827a; 8c048074  nop */
                        }
                        /* 8c04827a  mov.b @r13,r3 */
                        /* 8c04827c  tst r3,r3 */
                        /* 8c04827e  bt 0x8c048284 */
                        if ((u32)(s32)(s8)rd8(r13) == 0) {
                            fl_ = 2u;
                            break;
                        }
                        /* 8c048280  bra 0x8c047fe8; 8c048282  nop */
                    }
                    if (fl_ == 3u) {
                        fl_ = 0u;
                    } else if (fl_ == 2u) {
                        fl_ = 0u;
                        break;
                    }
                    /* 8c048174  mova @(0x8c0481e4),r0 */
                    /* 8c048176  fmov.s @r15,fr2 */
                    fr2 = rdf32(r15);
                    /* 8c048178  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c0481e4u);
                    /* 8c04817a  mov #64,r0 */
                    r0 = 0x40u;
                    /* 8c04817c  fmov.s @r15,fr1 */
                    /* 8c04817e  fmul fr3,fr2 */
                    /* 8c048180  fsub fr2,fr1 */
                    fr1 = rdf32(r15) - (fr2 * fr3);
                    /* 8c048182  fmov.s fr1,@r15 */
                    wrf32(r15, fr1);
                    /* 8c048184  bra 0x8c048284; 8c048186  mov.l r12,@(r0,r15) */
                    wr32(r0 + r15, r12);
                } else {
                    /* 8c047fe4  bra 0x8c048284; 8c047fe6  nop */
                }
            } while (0);
            /* 8c048284  mov #64,r0 */
            /* 8c048286  mov.l @(r0,r15),r3 */
            /* 8c048288  tst r3,r3 */
            /* 8c04828a  bf 0x8c048290 */
            if (rd32(r15 + 0x40u) != 0) break;
            /* 8c04828c  bra 0x8c047f9c; 8c04828e  nop */
        }
        /* 8c048290  mov.l @(0x8c0482bc),r2 */
        r2 = 0x8c0a7310u;
        /* 8c048292  mov.l @(0x8c0482b8),r3 */
        /* 8c048294  mov.l r11,@r3 */
        wr32(0x8c0a730cu, r11);
        /* 8c048296  fmov.s @r15,fr3 */
        fr3 = rdf32(r15);
        /* 8c048298  fmov.s fr3,@r2 */
        wrf32(r2, fr3);
    } else {
        /* 8c047f58  bra 0x8c04829a; 8c047f5a  nop */
    }
    /* 8c04829a  mov.w @(0x8c0482ae),r1 */
    /* 8c04829c  add r1,r15 */
    r15 += 0x84u;
    /* 8c04829e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0482a0  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c0482a2  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c0482a4  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c0482a6  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c0482a8  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0482aa  rts; 8c0482ac  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
