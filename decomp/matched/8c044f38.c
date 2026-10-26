#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

void fn_8c044f38(s32 param_1, u32 param_2, s32 param_3)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c044f38  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c044f3a  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c044f3c  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c044f3e  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c044f40  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c044f42  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c044f44  add #-24,r15 */
    r15 -= 24u;
    /* 8c044f46  mov.w @(0x8c04503e),r0 */
    /* 8c044f48  mov r4,r9 */
    r9 = r4;
    /* 8c044f4a  mov.l r6,@r15 */
    wr32(r15, r6);
    /* 8c044f4c  mov.l @(r0,r9),r11 */
    r11 = rd32(r4 + 0x108u);
    /* 8c044f4e  add #4,r0 */
    /* 8c044f50  mov.l @(r0,r9),r10 */
    r10 = rd32(r4 + 0x10cu);
    /* 8c044f52  add #112,r0 */
    /* 8c044f54  fmov.s @(r0,r10),fr3 */
    /* 8c044f56  mova @(0x8c04504c),r0 */
    /* 8c044f58  fmov.s @r0,fr2 */
    /* 8c044f5a  fabs fr3 */
    /* 8c044f5c  fcmp/gt fr3,fr2 */
    t = rdf32(0x8c04504cu) > f_abs(rdf32(r10 + 0x17cu));
    /* 8c044f5e  bf/s 0x8c044f66; 8c044f60  mov r5,r12 */
    r12 = r5;
    do {
        if (!t) {
            /* 8c044f66  mov #32,r0 */
            /* 8c044f68  mov r11,r4 */
            /* 8c044f6a  fmov.s @(r0,r4),fr5 */
            fr5 = rdf32(r11 + 0x20u);
            /* 8c044f6c  mov #20,r0 */
            /* 8c044f6e  fmov.s @(r0,r4),fr4 */
            fr4 = rdf32(r11 + 0x14u);
            /* 8c044f70  mov r15,r5 */
            /* 8c044f72  mov #8,r0 */
            /* 8c044f74  mov.l @(0x8c045050),r13 */
            r13 = 0x8c0612ccu;
            /* 8c044f76  add #12,r5 */
            r5 = r15 + 12u;
            /* 8c044f78  fmov.s @(r0,r4),fr6 */
            fr6 = rdf32(r11 + 0x8u);
            /* 8c044f7a  mov r5,r4 */
            /* 8c044f7c  add #8,r4 */
            r4 = r5 + 8u;
            /* 8c044f7e  fmov.s fr5,@r4 */
            wrf32(r4, fr5);
            /* 8c044f80  fmov.s fr4,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr4);
            /* 8c044f82  fmov.s fr6,@r5 */
            wrf32(r5, fr6);
            /* 8c044f84  mov r15,r5 */
            /* 8c044f86  add #12,r5 */
            r5 = r15 + 12u;
            /* 8c044f88  jsr @r13; 8c044f8a  mov r12,r4 */
            r4 = r12;
            sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r12;
            a.r[1] = r5;
            a.r[3] = 0;
            a.fr[0] = 0;
            r0 = tc_call(0x8c0612ccu, &a);
            fr0 = u2f(r0);
            r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c044f8c  mov #4,r0 */
            r0 = 0x4u;
            /* 8c044f8e  fmov.s fr0,@(r0,r15) */
            wrf32(r0 + r15, fr0);
            /* 8c044f90  mov.l @r15,r5 */
            /* 8c044f92  add #12,r5 */
            r5 = rd32(r15) + 12u;
            /* 8c044f94  jsr @r13; 8c044f96  mov r12,r4 */
            r4 = r12;
            a.r[0] = r12;
            a.r[1] = r5;
            a.r[3] = 0;
            a.fr[0] = fr4;
            r0 = tc_call(r13, &a);
            fr0 = u2f(r0);
            r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c044f98  mov.w @(0x8c045040),r5 */
            /* 8c044f9a  mov #8,r0 */
            r0 = 0x8u;
            /* 8c044f9c  fmov.s fr0,@(r0,r15) */
            wrf32(r0 + r15, fr0);
            /* 8c044f9e  add r11,r5 */
            r5 = 0xa8u + r11;
            /* 8c044fa0  jsr @r13; 8c044fa2  mov r12,r4 */
            r4 = r12;
            a.r[0] = r12;
            a.r[1] = r5;
            a.r[3] = 0;
            a.fr[0] = fr4;
            r0 = tc_call(r13, &a);
            fr0 = u2f(r0);
            r12 = sh4_r(12);
            /* 8c044fa4  fldi0 fr3 */
            /* 8c044fa6  fcmp/gt fr3,fr0 */
            /* 8c044fa8  bt 0x8c04509e */
            if (!(fr0 > (0.0f))) {
                /* 8c044faa  mov.l @r15,r6 */
                r6 = rd32(r15);
                /* 8c044fac  mov r12,r4 */
                /* 8c044fae  fmov.s @r4+,fr8 */
                fr8 = rdf32(r12);
                r4 = r12 + 4u;
                /* 8c044fb0  mov #8,r0 */
                /* 8c044fb2  add #12,r6 */
                r6 += 12u;
                /* 8c044fb4  fmov.s @(r0,r15),fr10 */
                fr10 = rdf32(r15 + 0x8u);
                /* 8c044fb6  fmov.s @r6+,fr7 */
                fr7 = rdf32(r6);
                r6 += 4u;
                /* 8c044fb8  mov r15,r7 */
                /* 8c044fba  fmov.s @r4+,fr9 */
                fr9 = rdf32(r4);
                r4 += 4u;
                /* 8c044fbc  add #12,r7 */
                r7 = r15 + 12u;
                /* 8c044fbe  fmov.s @r6+,fr6 */
                fr6 = rdf32(r6);
                r6 += 4u;
                /* 8c044fc0  mov r7,r5 */
                /* 8c044fc2  fmov.s @r4,fr5 */
                fr5 = rdf32(r4);
                /* 8c044fc4  add #8,r5 */
                r5 = r7 + 8u;
                /* 8c044fc6  fmov.s @r6,fr4 */
                fr4 = rdf32(r6);
                /* 8c044fc8  mov r15,r4 */
                r4 = r15;
                /* 8c044fca  fneg fr10 */
                /* 8c044fcc  fmov fr10,fr0 */
                fr0 = (-fr10);
                /* 8c044fce  fmac fr0,fr4,fr5 */
                fr5 = sh4_fmac(fr0, fr4, fr5);
                /* 8c044fd0  fmac fr0,fr6,fr9 */
                fr9 = sh4_fmac(fr0, fr6, fr9);
                /* 8c044fd2  mov.l @(0x8c045054),r2 */
                /* 8c044fd4  fmac fr0,fr7,fr8 */
                fr8 = sh4_fmac(fr0, fr7, fr8);
                /* 8c044fd6  fmov.s fr5,@r5 */
                wrf32(r5, fr5);
                /* 8c044fd8  fmov.s fr9,@-r5 */
                r5 -= 4u;
                wrf32(r5, fr9);
                /* 8c044fda  fmov.s fr8,@r7 */
                wrf32(r7, fr8);
                /* 8c044fdc  jsr @r2; 8c044fde  add #12,r4 */
                r4 += 12u;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[3] = r7;
                a.fr[0] = 0;
                r0 = tc_call(0x8c0612e4u, &a);
                fr0 = u2f(r0);
                r9 = sh4_r(9); r10 = sh4_r(10);
                /* 8c044fe0  fsqrt fr0 */
                fr0 = sh4_fsqrt_rm(fr0);
                /* 8c044fe2  mov.w @(0x8c045042),r0 */
                /* 8c044fe4  mov.l @(r0,r9),r0 */
                /* 8c044fe6  mov.l @r0,r0 */
                /* 8c044fe8  cmp/eq #10,r0 */
                t = rd32(rd32(r9 + 0x100u)) == 0xau;
                /* 8c044fea  fmov fr0,fr4 */
                fr4 = fr0;
                /* 8c044fec  bf/s 0x8c04501e; 8c044fee  fldi0 fr5 */
                fr5 = 0.0f;
                if (!t) {
                    /* 8c04501e  mov.w @(0x8c045042),r0 */
                    /* 8c045020  mov.l @(r0,r9),r0 */
                    /* 8c045022  mov.l @r0,r0 */
                    r0 = rd32(rd32(r9 + 0x100u));
                    /* 8c045024  cmp/eq #11,r0 */
                    /* 8c045026  bf 0x8c045058 */
                    if (r0 != 0xbu) {
                        /* 8c045058  mov.w @(0x8c045154),r0 */
                        /* 8c04505a  mov.l @(r0,r9),r0 */
                        /* 8c04505c  mov.l @r0,r0 */
                        r0 = rd32(rd32(r9 + 0x100u));
                        /* 8c04505e  cmp/eq #12,r0 */
                        /* 8c045060  bf 0x8c04509e */
                        if (r0 != 0xcu) break;
                        /* 8c045062  fldi0 fr3 */
                        /* 8c045064  fcmp/gt fr3,fr4 */
                        t = fr4 > (0.0f);
                        /* 8c045066  mov.w @(0x8c045156),r0 */
                        r0 = 0x10cu;
                        /* 8c045068  bf/s 0x8c045072; 8c04506a  mov.l @(r0,r9),r4 */
                        r4 = rd32(r0 + r9);
                        if (!t) {
                            /* 8c045072  mov.w @(0x8c04515a),r0 */
                            r0 = 0x2f0u;
                        } else {
                            /* 8c04506c  mov.w @(0x8c045158),r0 */
                            r0 = 0x2f4u;
                            /* 8c04506e  bra 0x8c045074; 8c045070  nop */
                        }
                        /* 8c045074  fmov.s @(r0,r4),fr2 */
                        /* 8c045076  fdiv fr2,fr4 */
                        fr4 = fr4 / rdf32(r0 + r4);
                    } else {
                        /* 8c045028  fldi0 fr3 */
                        /* 8c04502a  fcmp/gt fr3,fr4 */
                        t = fr4 > (0.0f);
                        /* 8c04502c  mov.w @(0x8c045044),r0 */
                        r0 = 0x10cu;
                        /* 8c04502e  bf/s 0x8c04503a; 8c045030  mov.l @(r0,r9),r4 */
                        r4 = rd32(r0 + r9);
                        if (!t) {
                            /* 8c04503a  bra 0x8c045078; 8c04503c  fmov fr5,fr4 */
                            fr4 = fr5;
                        } else {
                            /* 8c045032  mov.w @(0x8c04504a),r0 */
                            /* 8c045034  fmov.s @(r0,r4),fr2 */
                            fr2 = rdf32(r4 + 0x2e0u);
                            /* 8c045036  bra 0x8c045078; 8c045038  fdiv fr2,fr4 */
                            fr4 = fr4 / fr2;
                        }
                    }
                } else {
                    /* 8c044ff0  mov.w @(0x8c045044),r0 */
                    /* 8c044ff2  fldi0 fr3 */
                    fr3 = 0.0f;
                    /* 8c044ff4  mov.l @(r0,r9),r4 */
                    r4 = rd32(r9 + 0x10cu);
                    /* 8c044ff6  mov #4,r0 */
                    /* 8c044ff8  fmov.s @(r0,r15),fr2 */
                    /* 8c044ffa  fcmp/gt fr3,fr2 */
                    /* 8c044ffc  bf 0x8c04500c */
                    if (!(rdf32(r15 + 0x4u) > fr3)) {
                        /* 8c04500c  mov.w @(0x8c045048),r0 */
                        r0 = 0x2ccu;
                        /* 8c04500e  fmov.s @(r0,r4),fr2 */
                        /* 8c045010  fcmp/eq fr3,fr2 */
                        /* 8c045012  bf 0x8c045018 */
                        if (rdf32(r4 + 0x2ccu) != fr3) {
                            /* 8c045018  fmov.s @(r0,r4),fr3 */
                            fr3 = rdf32(r0 + r4);
                            /* 8c04501a  bra 0x8c045078; 8c04501c  fdiv fr3,fr4 */
                            fr4 = fr4 / fr3;
                        } else {
                            /* 8c045014  bra 0x8c045078; 8c045016  fmov fr5,fr4 */
                            fr4 = fr5;
                        }
                    } else {
                        /* 8c044ffe  mov.w @(0x8c045046),r0 */
                        r0 = 0x2d0u;
                        /* 8c045000  fmov.s @(r0,r4),fr2 */
                        /* 8c045002  fcmp/eq fr3,fr2 */
                        /* 8c045004  bt 0x8c045014 */
                        if (rdf32(r4 + 0x2d0u) == fr3) {
                            /* 8c045014  bra 0x8c045078; 8c045016  fmov fr5,fr4 */
                            fr4 = fr5;
                        } else {
                            /* 8c045006  fmov.s @(r0,r4),fr3 */
                            fr3 = rdf32(r0 + r4);
                            /* 8c045008  bra 0x8c045078; 8c04500a  fdiv fr3,fr4 */
                            fr4 = fr4 / fr3;
                        }
                    }
                }
                /* 8c045078  fldi1 fr5 */
                fr5 = 1.0f;
                /* 8c04507a  fcmp/gt fr5,fr4 */
                /* 8c04507c  bf 0x8c045082 */
                if (!(fr4 > fr5)) {
                    /* 8c045082  fneg fr5 */
                    fr5 = -fr5;
                    /* 8c045084  fcmp/gt fr4,fr5 */
                    /* 8c045086  bf 0x8c04508a */
                    if (fr5 > fr4) {
                        /* 8c045088  fmov fr5,fr4 */
                        fr4 = fr5;
                    }
                } else {
                    /* 8c04507e  bra 0x8c04508a; 8c045080  fmov fr5,fr4 */
                    fr4 = fr5;
                }
                /* 8c04508a  mov.w @(0x8c04515c),r0 */
                /* 8c04508c  mov #0,r3 */
                r3 = 0x0u;
                /* 8c04508e  mov.w @(0x8c04515e),r4 */
                r4 = 0x174u;
                /* 8c045090  mov.l @(r0,r10),r5 */
                r5 = rd32(r10 + 0x170u);
                /* 8c045092  cmp/gt r5,r3 */
                t = (s32)0x0u > (s32)r5;
                /* 8c045094  addc r3,r5 */
                { u32 o_ = r5; u32 x_ = r5 + r3; r5 = x_ + t; t = (o_ > x_) | (x_ > r5); }
                /* 8c045096  mov.l @(0x8c045168),r3 */
                /* 8c045098  shar r5 */
                r5 = (u32)((s32)r5 >> 1);
                /* 8c04509a  jsr @r3; 8c04509c  add r10,r4 */
                r4 += r10;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[3] = r7;
                a.fr[0] = fr4;
                r0 = tc_call(0x8c01484au, &a);
            }
        } else {
            /* 8c044f62  bra 0x8c04509e; 8c044f64  nop */
        }
    } while (0);
    /* 8c04509e  add #24,r15 */
    r15 += 24u;
    /* 8c0450a0  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0450a2  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c0450a4  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c0450a6  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c0450a8  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0450aa  rts; 8c0450ac  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
