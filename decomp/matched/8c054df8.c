#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

void fn_8c054df8(void)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c054df8  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c054dfa  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c054dfc  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c054dfe  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c054e00  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c054e02  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c054e04  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c054e06  add #-4,r15 */
    r15 -= 4u;
    /* 8c054e08  mov.l @(0x8c054f14),r1 */
    /* 8c054e0a  mov #0,r3 */
    /* 8c054e0c  mov.l @(0x8c054f10),r11 */
    r11 = 0x8c0fc48cu;
    /* 8c054e0e  mov.l r3,@r11 */
    wr32(0x8c0fc48cu, 0x0u);
    /* 8c054e10  mov.l @r1,r2 */
    /* 8c054e12  tst r2,r2 */
    /* 8c054e14  bf 0x8c054e1a */
    if (rd32(0x8c0a77f8u) != 0) {
        /* 8c054e1a  mov.l @(0x8c054f20),r2 */
        /* 8c054e1c  mov #-1,r3 */
        /* 8c054e1e  mov.l @(0x8c054f1c),r9 */
        r9 = 0x8c0fc4d8u;
        /* 8c054e20  mov.l @(0x8c054f18),r8 */
        r8 = 0x8c0fd7c8u;
        /* 8c054e22  mov.w @(0x8c054f0e),r13 */
        r13 = 0x90u;
        /* 8c054e24  mov.l r3,@r9 */
        wr32(0x8c0fc4d8u, 0xffffffffu);
        /* 8c054e26  mov.l @r2,r12 */
        r12 = rd32(0x8c0fd7c0u);
        /* 8c054e28  tst r12,r12 */
        t = r12 == 0;
        /* 8c054e2a  bt/s 0x8c054e32; 8c054e2c  add r8,r13 */
        r13 += r8;
        if (!t) {
            /* 8c054e2e  jsr @r12; 8c054e30  nop */
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.fr[0] = fr4;
            r0 = tc_call(r12, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        }
        /* 8c054e32  mov.l @(0x8c054f24),r1 */
        /* 8c054e34  jsr @r1; 8c054e36  nop */
        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.fr[0] = 0;
        r0 = tc_call(0x8c066adau, &a);
        r8 = sh4_r(8); r9 = sh4_r(9); r13 = sh4_r(13);
        /* 8c054e38  mov.l @(0x8c054f28),r5 */
        r5 = 0x80000000u;
        /* 8c054e3a  mov #3,r4 */
        r4 = 0x3u;
        do {
            /* 8c054e3c  mov.l @(40,r13),r3 */
            /* 8c054e3e  tst r5,r3 */
            /* 8c054e40  bf 0x8c054e46 */
            if ((rd32(r13 + 40u) & r5) == 0) {
                /* 8c054e42  bra 0x8c054e4e; 8c054e44  mov.l r4,@r9 */
                wr32(r9, r4);
                break;
            }
            /* 8c054e46  add #-1,r4 */
            r4 -= 1u;
            /* 8c054e48  cmp/pz r4 */
            t = (s32)r4 >= 0;
            /* 8c054e4a  bt/s 0x8c054e3c; 8c054e4c  add #-48,r13 */
            r13 -= 48u;
        } while (t);
        /* 8c054e4e  mov.l @r9,r3 */
        /* 8c054e50  cmp/pz r3 */
        /* 8c054e52  bt 0x8c054e58 */
        if ((s32)rd32(r9) >= 0) {
            /* 8c054e58  mov.l @(0x8c054f2c),r12 */
            r12 = 0x8c0a7804u;
            /* 8c054e5a  mov r13,r10 */
            r10 = r13;
            /* 8c054e5c  mov r13,r0 */
            /* 8c054e5e  nop */
            /* 8c054e60  mov.b @r0,r0 */
            /* 8c054e62  tst #0x40,r0 */
            t = ((u32)(s32)(s8)rd8(r13) & 0x40u) == 0;
            /* 8c054e64  bt/s 0x8c054e6e; 8c054e66  fldi1 fr4 */
            fr4 = 1.0f;
            if (!t) {
                /* 8c054e68  fmov.s @r12,fr3 */
                /* 8c054e6a  fsub fr4,fr3 */
                fr3 = rdf32(r12) - fr4;
                /* 8c054e6c  fmov.s fr3,@r12 */
                wrf32(r12, fr3);
            }
            /* 8c054e6e  mov r10,r0 */
            /* 8c054e70  nop */
            /* 8c054e72  mov.b @r0,r0 */
            /* 8c054e74  tst #0x80,r0 */
            t = ((u32)(s32)(s8)rd8(r10) & 0x80u) == 0;
            /* 8c054e76  bt/s 0x8c054e80; 8c054e78  mov r10,r0 */
            r0 = r10;
            if (!t) {
                /* 8c054e7a  fmov.s @r12,fr3 */
                /* 8c054e7c  fadd fr4,fr3 */
                fr3 = rdf32(r12) + fr4;
                /* 8c054e7e  fmov.s fr3,@r12 */
                wrf32(r12, fr3);
            }
            /* 8c054e80  mov.b @r0,r0 */
            /* 8c054e82  tst #0x10,r0 */
            /* 8c054e84  bt 0x8c054e8e */
            if (((u32)(s32)(s8)rd8(r0) & 0x10u) != 0) {
                /* 8c054e86  mov #4,r0 */
                r0 = 0x4u;
                /* 8c054e88  fmov.s @(r0,r12),fr3 */
                /* 8c054e8a  fsub fr4,fr3 */
                fr3 = rdf32(r12 + 0x4u) - fr4;
                /* 8c054e8c  fmov.s fr3,@(r0,r12) */
                wrf32(r0 + r12, fr3);
            }
            /* 8c054e8e  mov r10,r0 */
            /* 8c054e90  nop */
            /* 8c054e92  mov.b @r0,r0 */
            /* 8c054e94  tst #0x20,r0 */
            /* 8c054e96  bt 0x8c054ea0 */
            if (((u32)(s32)(s8)rd8(r10) & 0x20u) != 0) {
                /* 8c054e98  mov #4,r0 */
                r0 = 0x4u;
                /* 8c054e9a  fmov.s @(r0,r12),fr3 */
                /* 8c054e9c  fadd fr4,fr3 */
                fr3 = rdf32(r12 + 0x4u) + fr4;
                /* 8c054e9e  fmov.s fr3,@(r0,r12) */
                wrf32(r0 + r12, fr3);
            }
            /* 8c054ea0  mov.l @r9,r3 */
            r3 = rd32(r9);
            /* 8c054ea2  mova @(0x8c054f30),r0 */
            /* 8c054ea4  fmov.s @r0,fr5 */
            fr5 = rdf32(0x8c054f30u);
            /* 8c054ea6  mov #12,r0 */
            /* 8c054ea8  mov r3,r2 */
            r2 = r3;
            /* 8c054eaa  shll r3 */
            r3 <<= 1;
            /* 8c054eac  add r2,r3 */
            r3 += r2;
            /* 8c054eae  shll2 r3 */
            r3 <<= 4;
            /* 8c054eb0  shll2 r3 */
            /* 8c054eb2  add r8,r3 */
            r3 += r8;
            /* 8c054eb4  fmov.s @(r0,r3),fr3 */
            /* 8c054eb6  fabs fr3 */
            fr3 = f_abs(rdf32(r3 + 0xcu));
            /* 8c054eb8  fcmp/gt fr5,fr3 */
            /* 8c054eba  bf 0x8c054ed6 */
            if (!(fr3 > fr5)) {
                /* 8c054ed6  fldi0 fr4 */
                fr4 = 0.0f;
            } else {
                /* 8c054ebc  mov.l @r9,r2 */
                r2 = rd32(r9);
                /* 8c054ebe  mova @(0x8c054f34),r0 */
                /* 8c054ec0  fmov.s @r0,fr3 */
                fr3 = rdf32(0x8c054f34u);
                /* 8c054ec2  mov #12,r0 */
                /* 8c054ec4  mov r2,r3 */
                r3 = r2;
                /* 8c054ec6  shll r2 */
                r2 <<= 1;
                /* 8c054ec8  add r3,r2 */
                r2 += r3;
                /* 8c054eca  shll2 r2 */
                r2 <<= 4;
                /* 8c054ecc  shll2 r2 */
                /* 8c054ece  add r8,r2 */
                r2 += r8;
                /* 8c054ed0  fmov.s @(r0,r2),fr4 */
                fr4 = rdf32(r2 + 0xcu);
                /* 8c054ed2  bra 0x8c054ed8; 8c054ed4  fmul fr3,fr4 */
                fr4 = fr4 * fr3;
            }
            /* 8c054ed8  mov.l @r9,r2 */
            r2 = rd32(r9);
            /* 8c054eda  mov #16,r0 */
            /* 8c054edc  mov r2,r3 */
            r3 = r2;
            /* 8c054ede  shll r2 */
            r2 <<= 1;
            /* 8c054ee0  add r3,r2 */
            r2 += r3;
            /* 8c054ee2  shll2 r2 */
            r2 <<= 4;
            /* 8c054ee4  shll2 r2 */
            /* 8c054ee6  add r8,r2 */
            r2 += r8;
            /* 8c054ee8  fmov.s @(r0,r2),fr3 */
            /* 8c054eea  fabs fr3 */
            /* 8c054eec  fcmp/gt fr5,fr3 */
            t = f_abs(rdf32(r2 + 0x10u)) > fr5;
            /* 8c054eee  bf/s 0x8c054f38; 8c054ef0  fmov fr4,fr0 */
            fr0 = fr4;
            if (!t) {
                /* 8c054f38  fldi0 fr3 */
                fr3 = 0.0f;
                /* 8c054f3a  fmov.s fr3,@r15 */
                wrf32(r15, fr3);
            } else {
                /* 8c054ef2  mov.l @r9,r2 */
                r2 = rd32(r9);
                /* 8c054ef4  mova @(0x8c054f34),r0 */
                /* 8c054ef6  fmov.s @r0,fr3 */
                fr3 = rdf32(0x8c054f34u);
                /* 8c054ef8  mov #16,r0 */
                /* 8c054efa  mov r2,r3 */
                r3 = r2;
                /* 8c054efc  shll r2 */
                r2 <<= 1;
                /* 8c054efe  add r3,r2 */
                r2 += r3;
                /* 8c054f00  shll2 r2 */
                r2 <<= 4;
                /* 8c054f02  shll2 r2 */
                /* 8c054f04  add r8,r2 */
                r2 += r8;
                /* 8c054f06  fmov.s @(r0,r2),fr2 */
                /* 8c054f08  fmul fr3,fr2 */
                fr2 = rdf32(r2 + 0x10u) * fr3;
                /* 8c054f0a  bra 0x8c054f3c; 8c054f0c  fmov.s fr2,@r15 */
                wrf32(r15, fr2);
            }
            /* 8c054f3c  mov.l @(0x8c055010),r3 */
            /* 8c054f3e  fmov.s @r12,fr2 */
            fr2 = rdf32(r12);
            /* 8c054f40  fmov.s @r3,fr3 */
            fr3 = rdf32(0x8c0a76ccu);
            /* 8c054f42  mov.l @(0x8c055014),r13 */
            r13 = 0x8c0a780cu;
            /* 8c054f44  fmac fr0,fr3,fr2 */
            fr2 = sh4_fmac(fr0, fr3, fr2);
            /* 8c054f46  mov.l @(0x8c055018),r2 */
            r2 = 0x8c0a7814u;
            /* 8c054f48  fmov.s fr2,@r12 */
            wrf32(r12, fr2);
            /* 8c054f4a  fmov.s @r13,fr3 */
            /* 8c054f4c  fsub fr3,fr2 */
            /* 8c054f4e  fmov.s @r2,fr3 */
            /* 8c054f50  fadd fr2,fr3 */
            fr3 = rdf32(0x8c0a7814u) + (fr2 - rdf32(0x8c0a780cu));
            /* 8c054f52  fldi0 fr2 */
            fr2 = 0.0f;
            /* 8c054f54  fmov.s fr3,@r2 */
            wrf32(r2, fr3);
            /* 8c054f56  fmov.s @r12,fr3 */
            /* 8c054f58  fcmp/gt fr3,fr2 */
            t = fr2 > rdf32(r12);
            /* 8c054f5a  bf/s 0x8c054f60; 8c054f5c  fldi1 fr3 */
            fr3 = 1.0f;
            if (t) {
                /* 8c054f5e  fmov.s fr2,@r12 */
                wrf32(r12, fr2);
            }
            /* 8c054f60  mov.l @(0x8c05501c),r3 */
            /* 8c054f62  fneg fr3 */
            fr3 = -fr3;
            /* 8c054f64  fmov.s @r3,fr4 */
            fr4 = rdf32(0x8c0fc430u);
            /* 8c054f66  fmov.s @r12,fr2 */
            fr2 = rdf32(r12);
            /* 8c054f68  fadd fr3,fr4 */
            fr4 = fr4 + fr3;
            /* 8c054f6a  fcmp/gt fr4,fr2 */
            /* 8c054f6c  bf 0x8c054f70 */
            if (fr2 > fr4) {
                /* 8c054f6e  fmov.s fr4,@r12 */
                wrf32(r12, fr4);
            }
            /* 8c054f70  mova @(0x8c055020),r0 */
            /* 8c054f72  mov.l @(0x8c055024),r3 */
            /* 8c054f74  fmov.s @r12,fr4 */
            fr4 = rdf32(r12);
            /* 8c054f76  fmov.s @r0,fr3 */
            fr3 = rdf32(0x8c055020u);
            /* 8c054f78  jsr @r3; 8c054f7a  fadd fr3,fr4 */
            fr4 = fr4 + fr3;
            sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.fr[0] = fr4;
            r0 = tc_call(0x8c068140u, &a);
            fr0 = u2f(r0);
            r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c054f7c  mov.l @(0x8c055010),r3 */
            /* 8c054f7e  mov #4,r0 */
            r0 = 0x4u;
            /* 8c054f80  fmov fr0,fr3 */
            fr3 = fr0;
            /* 8c054f82  fmov.s fr0,@r12 */
            wrf32(r12, fr0);
            /* 8c054f84  fmov.s fr3,@r13 */
            wrf32(r13, fr3);
            /* 8c054f86  fmov.s @r3,fr2 */
            fr2 = rdf32(0x8c0a76ccu);
            /* 8c054f88  fmov.s @r15,fr3 */
            fr3 = rdf32(r15);
            /* 8c054f8a  fmov.s @(r0,r12),fr1 */
            fr1 = rdf32(r12 + 0x4u);
            /* 8c054f8c  fmul fr3,fr2 */
            fr2 = fr2 * fr3;
            /* 8c054f8e  mov.l @(0x8c055028),r3 */
            r3 = 0x8c0a7818u;
            /* 8c054f90  fsub fr2,fr1 */
            fr1 = fr1 - fr2;
            /* 8c054f92  fmov fr1,fr2 */
            fr2 = fr1;
            /* 8c054f94  fmov.s fr1,@(r0,r12) */
            wrf32(r0 + r12, fr1);
            /* 8c054f96  fmov.s @(r0,r13),fr3 */
            /* 8c054f98  fsub fr3,fr2 */
            /* 8c054f9a  fmov.s @r3,fr3 */
            /* 8c054f9c  fadd fr2,fr3 */
            fr3 = rdf32(0x8c0a7818u) + (fr2 - rdf32(r13 + 0x4u));
            /* 8c054f9e  fldi0 fr2 */
            fr2 = 0.0f;
            /* 8c054fa0  fmov.s fr3,@r3 */
            wrf32(r3, fr3);
            /* 8c054fa2  fmov.s @(r0,r12),fr3 */
            /* 8c054fa4  fcmp/gt fr3,fr2 */
            t = fr2 > rdf32(r12 + 0x4u);
            /* 8c054fa6  bf/s 0x8c054fac; 8c054fa8  fldi1 fr3 */
            fr3 = 1.0f;
            if (t) {
                /* 8c054faa  fmov.s fr2,@(r0,r12) */
                wrf32(r0 + r12, fr2);
            }
            /* 8c054fac  mov.l @(0x8c05502c),r3 */
            /* 8c054fae  fneg fr3 */
            fr3 = -fr3;
            /* 8c054fb0  fmov.s @r3,fr4 */
            fr4 = rdf32(0x8c0fc434u);
            /* 8c054fb2  fmov.s @(r0,r12),fr2 */
            fr2 = rdf32(r0 + r12);
            /* 8c054fb4  fadd fr3,fr4 */
            fr4 = fr4 + fr3;
            /* 8c054fb6  fcmp/gt fr4,fr2 */
            /* 8c054fb8  bf 0x8c054fbc */
            if (fr2 > fr4) {
                /* 8c054fba  fmov.s fr4,@(r0,r12) */
                wrf32(r0 + r12, fr4);
            }
            /* 8c054fbc  mova @(0x8c055020),r0 */
            /* 8c054fbe  mov.l @(0x8c055024),r3 */
            /* 8c054fc0  fmov.s @r0,fr3 */
            fr3 = rdf32(0x8c055020u);
            /* 8c054fc2  mov #4,r0 */
            /* 8c054fc4  fmov.s @(r0,r12),fr4 */
            fr4 = rdf32(r12 + 0x4u);
            /* 8c054fc6  jsr @r3; 8c054fc8  fadd fr3,fr4 */
            fr4 = fr4 + fr3;
            a.fr[0] = fr4;
            r0 = tc_call(0x8c068140u, &a);
            fr0 = u2f(r0);
            r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c054fca  mov.l @(0x8c055030),r3 */
            /* 8c054fcc  mov #4,r0 */
            r0 = 0x4u;
            /* 8c054fce  fmov fr0,fr3 */
            fr3 = fr0;
            /* 8c054fd0  fmov.s fr0,@(r0,r12) */
            wrf32(r0 + r12, fr0);
            /* 8c054fd2  fmov.s fr3,@(r0,r13) */
            wrf32(r0 + r13, fr3);
            /* 8c054fd4  mov.l @r10,r2 */
            /* 8c054fd6  tst r3,r2 */
            /* 8c054fd8  bt 0x8c054fde */
            if ((rd32(r10) & 0x00020004u) != 0) {
                /* 8c054fda  mov #1,r0 */
                /* 8c054fdc  mov.l r0,@r11 */
                wr32(r11, 0x1u);
            }
            /* 8c054fde  mov.l @r10,r2 */
            /* 8c054fe0  mov.l @(0x8c055034),r3 */
            /* 8c054fe2  tst r3,r2 */
            /* 8c054fe4  bt 0x8c054fec */
            if ((rd32(r10) & 0x00010002u) != 0) {
                /* 8c054fe6  mov.l @r11,r0 */
                /* 8c054fe8  or #0x02,r0 */
                /* 8c054fea  mov.l r0,@r11 */
                wr32(r11, (rd32(r11) | 0x02u));
            }
            /* 8c054fec  mov.l @r10,r2 */
            /* 8c054fee  mov.w @(0x8c05500c),r3 */
            /* 8c054ff0  tst r3,r2 */
            /* 8c054ff2  bt 0x8c054ffa */
            if ((rd32(r10) & 0x600u) != 0) {
                /* 8c054ff4  mov.l @r11,r0 */
                /* 8c054ff6  or #0x04,r0 */
                /* 8c054ff8  mov.l r0,@r11 */
                wr32(r11, (rd32(r11) | 0x04u));
            }
        } else {
            /* 8c054e54  bra 0x8c054ffa; 8c054e56  nop */
        }
    } else {
        /* 8c054e16  bra 0x8c054ffa; 8c054e18  nop */
    }
    /* 8c054ffa  add #4,r15 */
    r15 += 4u;
    /* 8c054ffc  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c054ffe  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c055000  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c055002  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c055004  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c055006  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c055008  rts; 8c05500a  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
