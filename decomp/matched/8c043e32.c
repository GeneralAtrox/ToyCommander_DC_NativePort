#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c043e32(s32 param_2)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9;
    /* 8c043e32  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c043e34  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c043e36  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c043e38  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c043e3a  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c043e3c  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c043e3e  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c043e40  mov.w @(0x8c043e88),r0 */
    /* 8c043e42  add r0,r15 */
    r15 += 0xffffff5cu;
    /* 8c043e44  mov.l r4,@(8,r15) */
    wr32(r15 + 8u, r4);
    /* 8c043e46  mov r15,r12 */
    /* 8c043e48  mov.w @(0x8c043e8a),r0 */
    /* 8c043e4a  add #84,r12 */
    r12 = r15 + 84u;
    /* 8c043e4c  mov.l @(4,r4),r4 */
    r4 = rd32(r4 + 4u);
    /* 8c043e4e  mov.l @(r0,r4),r13 */
    r13 = rd32(r4 + 0x10cu);
    /* 8c043e50  mov #84,r0 */
    /* 8c043e52  mov.l @(r0,r13),r0 */
    r0 = rd32(r13 + 0x54u);
    /* 8c043e54  cmp/eq #1,r0 */
    t = r0 == 0x1u;
    /* 8c043e56  bt/s 0x8c043e62; 8c043e58  mov r0,r5 */
    r5 = r0;
    /* 8c043e5a  mov r5,r0 */
    /* 8c043e5c  nop */
    /* 8c043e5e  cmp/eq #2,r0 */
    /* 8c043e60  bf 0x8c043e98 */
    do {
        if (t || r5 == 0x2u) {
            /* 8c043e62  mov.w @(0x8c043e8c),r0 */
            /* 8c043e64  mov.l @(r0,r4),r13 */
            r13 = rd32(r4 + 0x108u);
            /* 8c043e66  mov #76,r0 */
            /* 8c043e68  fmov.s @(r0,r13),fr3 */
            fr3 = rdf32(r13 + 0x4cu);
            /* 8c043e6a  mov #80,r0 */
            r0 = 0x50u;
            /* 8c043e6c  fmov.s @(r0,r13),fr2 */
            /* 8c043e6e  fcmp/gt fr3,fr2 */
            /* 8c043e70  bt 0x8c043e74 */
            if (!(rdf32(r13 + 0x50u) > fr3)) {
                /* 8c043e72  mov #76,r0 */
                r0 = 0x4cu;
            }
            /* 8c043e74  fmov.s @(r0,r13),fr4 */
            fr4 = rdf32(r0 + r13);
            /* 8c043e76  mov r13,r5 */
            /* 8c043e78  mov.l @(0x8c043e90),r3 */
            /* 8c043e7a  add #36,r5 */
            r5 = r13 + 36u;
            /* 8c043e7c  fsqrt fr4 */
            fr4 = sh4_fsqrt_rm(fr4);
            /* 8c043e7e  jsr @r3; 8c043e80  mov r12,r4 */
            r4 = r12;
            sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r12;
            a.r[1] = r5;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            r0 = tc_call(0x8c034396u, &a);
            r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c043e82  mov.l @(0x8c043e94),r2 */
            r2 = 0x8c05f198u;
            /* 8c043e84  bra 0x8c043f40; 8c043e86  nop */
        } else {
            /* 8c043e98  mov #84,r0 */
            /* 8c043e9a  mov.l @(r0,r13),r0 */
            /* 8c043e9c  cmp/eq #3,r0 */
            /* 8c043e9e  bt 0x8c043ea4 */
            if (rd32(r13 + 0x54u) != 0x3u) {
                /* 8c043ea0  bra 0x8c044100; 8c043ea2  nop */
                break;
            }
            /* 8c043ea4  mov.w @(0x8c04401a),r0 */
            /* 8c043ea6  mov.l @(r0,r4),r11 */
            r11 = rd32(r4 + 0x108u);
            /* 8c043ea8  mov #76,r0 */
            /* 8c043eaa  fmov.s @(r0,r11),fr3 */
            fr3 = rdf32(r11 + 0x4cu);
            /* 8c043eac  mov #80,r0 */
            r0 = 0x50u;
            /* 8c043eae  fmov.s @(r0,r11),fr2 */
            /* 8c043eb0  fcmp/gt fr3,fr2 */
            /* 8c043eb2  bt 0x8c043eb6 */
            if (!(rdf32(r11 + 0x50u) > fr3)) {
                /* 8c043eb4  mov #76,r0 */
                r0 = 0x4cu;
            }
            /* 8c043eb6  fmov.s @(r0,r11),fr4 */
            /* 8c043eb8  mov r15,r5 */
            /* 8c043eba  mov #32,r0 */
            /* 8c043ebc  mov r15,r6 */
            /* 8c043ebe  fsqrt fr4 */
            fr4 = sh4_fsqrt_rm(rdf32(r0 + r11));
            /* 8c043ec0  add #40,r5 */
            r5 = r15 + 40u;
            /* 8c043ec2  fmov.s @(r0,r11),fr7 */
            fr7 = rdf32(r11 + 0x20u);
            /* 8c043ec4  mov #20,r0 */
            /* 8c043ec6  mov r5,r4 */
            /* 8c043ec8  add #8,r4 */
            r4 = r5 + 8u;
            /* 8c043eca  fmov.s @(r0,r11),fr5 */
            fr5 = rdf32(r11 + 0x14u);
            /* 8c043ecc  mov #8,r0 */
            /* 8c043ece  fmov.s @(r0,r11),fr6 */
            fr6 = rdf32(r11 + 0x8u);
            /* 8c043ed0  add #40,r6 */
            r6 = r15 + 40u;
            /* 8c043ed2  fmov.s fr7,@r4 */
            wrf32(r4, fr7);
            /* 8c043ed4  fmov.s fr5,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr5);
            /* 8c043ed6  mov r15,r4 */
            /* 8c043ed8  add #40,r4 */
            r4 = r15 + 40u;
            /* 8c043eda  fmov.s fr6,@r5 */
            wrf32(r5, fr6);
            /* 8c043edc  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c043ede  mov r6,r5 */
            /* 8c043ee0  add #8,r5 */
            r5 = r6 + 8u;
            /* 8c043ee2  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c043ee4  fmov fr4,fr7 */
            fr7 = fr4;
            /* 8c043ee6  fmul fr7,fr5 */
            fr5 = fr5 * fr7;
            /* 8c043ee8  fmov.s @r4,fr4 */
            fr4 = rdf32(r4);
            /* 8c043eea  fmul fr7,fr6 */
            fr6 = fr6 * fr7;
            /* 8c043eec  fmul fr7,fr4 */
            fr4 = fr4 * fr7;
            /* 8c043eee  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c043ef0  fmov.s fr5,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr5);
            /* 8c043ef2  mov r11,r5 */
            /* 8c043ef4  fmov.s fr6,@r6 */
            wrf32(r6, fr6);
            /* 8c043ef6  mov r15,r6 */
            /* 8c043ef8  add #40,r6 */
            r6 = r15 + 40u;
            /* 8c043efa  mov r6,r4 */
            /* 8c043efc  add #36,r5 */
            r5 = r11 + 36u;
            /* 8c043efe  fmov.s @r5+,fr8 */
            fr8 = rdf32(r5);
            r5 += 4u;
            /* 8c043f00  mov #116,r0 */
            /* 8c043f02  fmov.s @r4+,fr5 */
            fr5 = rdf32(r6);
            r4 = r6 + 4u;
            /* 8c043f04  mov #0,r3 */
            r3 = 0x0u;
            /* 8c043f06  fmov.s @r5+,fr9 */
            fr9 = rdf32(r5);
            r5 += 4u;
            /* 8c043f08  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c043f0a  fadd fr8,fr5 */
            fr5 = fr5 + fr8;
            /* 8c043f0c  fmov.s @r5,fr4 */
            fr4 = rdf32(r5);
            /* 8c043f0e  fmov.s @r4,fr7 */
            fr7 = rdf32(r4);
            /* 8c043f10  fadd fr9,fr6 */
            fr6 = fr6 + fr9;
            /* 8c043f12  fadd fr4,fr7 */
            fr7 = fr7 + fr4;
            /* 8c043f14  fmov.s fr7,@r4 */
            wrf32(r4, fr7);
            /* 8c043f16  fmov.s fr6,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr6);
            /* 8c043f18  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
            /* 8c043f1a  mov.l @(r0,r13),r4 */
            r4 = rd32(r13 + 0x74u);
            /* 8c043f1c  cmp/gt r4,r3 */
            t = (s32)0x0u > (s32)r4;
            /* 8c043f1e  addc r3,r4 */
            { u32 o_ = r4; u32 x_ = r4 + r3; r4 = x_ + t; t = (o_ > x_) | (x_ > r4); }
            /* 8c043f20  mov.l @(0x8c044028),r3 */
            /* 8c043f22  jsr @r3; 8c043f24  shar r4 */
            t = r4 & 1u; r4 = (u32)((s32)r4 >> 1);
            sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = 0;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            r0 = tc_call(0x8c0611d0u, &a);
            fr0 = u2f(r0);
            r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c043f26  mov #108,r0 */
            /* 8c043f28  mov r11,r5 */
            /* 8c043f2a  fmov.s @(r0,r13),fr5 */
            /* 8c043f2c  mova @(0x8c04402c),r0 */
            /* 8c043f2e  mov.l @(0x8c044030),r3 */
            /* 8c043f30  mov r15,r6 */
            /* 8c043f32  fmul fr0,fr5 */
            fr5 = rdf32(r13 + 0x6cu) * fr0;
            /* 8c043f34  fmov.s @r0,fr4 */
            fr4 = rdf32(0x8c04402cu);
            /* 8c043f36  add #40,r6 */
            r6 = r15 + 40u;
            /* 8c043f38  add #36,r5 */
            r5 = r11 + 36u;
            /* 8c043f3a  jsr @r3; 8c043f3c  mov r12,r4 */
            r4 = r12;
            a.r[0] = r12;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = 0;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            r0 = tc_call(0x8c0343b4u, &a);
            r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c043f3e  mov.l @(0x8c044034),r2 */
            r2 = 0x8c05f1a6u;
        }
        /* 8c043f40  mov.l @(0x8c044038),r3 */
        /* 8c043f42  mov.w @(0x8c04401c),r0 */
        /* 8c043f44  mov.l r2,@(12,r15) */
        wr32(r15 + 12u, r2);
        /* 8c043f46  mov.l @r3,r1 */
        /* 8c043f48  mov.l @(r0,r1),r2 */
        r2 = rd32(rd32(0x8c0c78a0u) + 0xccu);
        /* 8c043f4a  mov #36,r0 */
        /* 8c043f4c  mov r2,r6 */
        r6 = r2;
        /* 8c043f4e  mov.l r2,@r15 */
        wr32(r15, r2);
        /* 8c043f50  mov.w @(0x8c04401e),r2 */
        /* 8c043f52  add r6,r2 */
        /* 8c043f54  mov.l r2,@(20,r15) */
        wr32(r15 + 20u, (r6 + 0xacu));
        /* 8c043f56  mov.l @(8,r15),r2 */
        /* 8c043f58  add #8,r2 */
        r2 = rd32(r15 + 8u) + 8u;
        /* 8c043f5a  mov r2,r7 */
        r7 = r2;
        /* 8c043f5c  mov.l r2,@(4,r15) */
        wr32(r15 + 4u, r2);
        /* 8c043f5e  mov.l @r7,r2 */
        r2 = rd32(r2);
        /* 8c043f60  fmov.s @(r0,r6),fr0 */
        fr0 = rdf32(r6 + 0x24u);
        /* 8c043f62  mov #12,r0 */
        /* 8c043f64  lds r2,fpul */
        fpul = r2;
        /* 8c043f66  fmov.s @(r0,r6),fr2 */
        fr2 = rdf32(r6 + 0xcu);
        /* 8c043f68  mov #24,r0 */
        r0 = 0x18u;
        /* 8c043f6a  float fpul,fr3 */
        /* 8c043f6c  fmac fr0,fr3,fr2 */
        fr2 = sh4_fmac(fr0, ((f32)(s32)fpul), fr2);
        /* 8c043f6e  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c043f70  mov #16,r0 */
        /* 8c043f72  mov.l @(4,r7),r2 */
        /* 8c043f74  fmov.s @(r0,r6),fr2 */
        /* 8c043f76  mov #40,r0 */
        /* 8c043f78  lds r2,fpul */
        /* 8c043f7a  fmov.s @(r0,r6),fr0 */
        /* 8c043f7c  float fpul,fr3 */
        /* 8c043f7e  fmac fr0,fr3,fr2 */
        fr2 = sh4_fmac(rdf32(r6 + 0x28u), ((f32)(s32)rd32(r7 + 4u)), rdf32(r6 + 0x10u));
        /* 8c043f80  mov #32,r0 */
        r0 = 0x20u;
        /* 8c043f82  mov r15,r5 */
        /* 8c043f84  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c043f86  mov #20,r0 */
        /* 8c043f88  mov.l @(8,r7),r2 */
        r2 = rd32(r7 + 8u);
        /* 8c043f8a  add #56,r5 */
        r5 = r15 + 56u;
        /* 8c043f8c  fmov.s @(r0,r6),fr2 */
        fr2 = rdf32(r6 + 0x14u);
        /* 8c043f8e  mov #44,r0 */
        /* 8c043f90  lds r2,fpul */
        fpul = r2;
        /* 8c043f92  mov r5,r4 */
        /* 8c043f94  fmov.s @(r0,r6),fr0 */
        fr0 = rdf32(r6 + 0x2cu);
        /* 8c043f96  add #8,r4 */
        r4 = r5 + 8u;
        /* 8c043f98  mov.w @(0x8c044020),r0 */
        r0 = 0xa0u;
        /* 8c043f9a  float fpul,fr3 */
        fr3 = (f32)(s32)fpul;
        /* 8c043f9c  fldi0 fr4 */
        fr4 = 0.0f;
        /* 8c043f9e  fmac fr0,fr3,fr2 */
        fr2 = sh4_fmac(fr0, fr3, fr2);
        /* 8c043fa0  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c043fa2  mov #68,r0 */
        /* 8c043fa4  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c043fa6  fmov.s fr4,@r4 */
        wrf32(r4, fr4);
        /* 8c043fa8  fmov.s fr4,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr4);
        /* 8c043faa  mov.l r12,@(52,r15) */
        wr32(r15 + 52u, r12);
        /* 8c043fac  mov.l @r15,r6 */
        r6 = rd32(r15);
        /* 8c043fae  mov r6,r3 */
        /* 8c043fb0  add #92,r3 */
        /* 8c043fb2  mov.l r3,@(r0,r15) */
        wr32(r15 + 0x44u, (r6 + 92u));
        /* 8c043fb4  mov #64,r0 */
        /* 8c043fb6  mov.l @(r0,r6),r3 */
        r3 = rd32(r6 + 0x40u);
        /* 8c043fb8  mov.l @(60,r6),r5 */
        r5 = rd32(r6 + 60u);
        /* 8c043fba  mul.l r5,r3 */
        /* 8c043fbc  sts macl,r3 */
        r3 = (r3 * r5);
        /* 8c043fbe  mov.l r3,@(28,r15) */
        wr32(r15 + 28u, r3);
        /* 8c043fc0  mov.l @(4,r15),r4 */
        r4 = rd32(r15 + 4u);
        /* 8c043fc2  mov r3,r8 */
        r8 = r3;
        /* 8c043fc4  mov.l @(4,r15),r3 */
        r3 = rd32(r15 + 4u);
        /* 8c043fc6  mov.l @(8,r4),r4 */
        r4 = rd32(r4 + 8u);
        /* 8c043fc8  mov.l @(4,r3),r2 */
        r2 = rd32(r3 + 4u);
        /* 8c043fca  mul.l r8,r4 */
        /* 8c043fcc  mov r4,r1 */
        /* 8c043fce  sts macl,r8 */
        r8 = (r4 * r8);
        /* 8c043fd0  mul.l r5,r2 */
        /* 8c043fd2  sts macl,r5 */
        /* 8c043fd4  mov.l r5,@(36,r15) */
        wr32(r15 + 36u, ((r2 * r5)));
        /* 8c043fd6  mov.l r4,@(16,r15) */
        wr32(r15 + 16u, r4);
        /* 8c043fd8  mov.l @(4,r15),r3 */
        /* 8c043fda  mov.l @(20,r3),r2 */
        r2 = rd32(rd32(r15 + 4u) + 20u);
        /* 8c043fdc  cmp/ge r2,r1 */
        /* 8c043fde  bf 0x8c043fe4 */
        if ((s32)r4 < (s32)r2) {
            for (;;) {
                /* 8c043fe4  mov #32,r0 */
                /* 8c043fe6  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x20u);
                /* 8c043fe8  mov.w @(0x8c044022),r0 */
                r0 = 0x9cu;
                /* 8c043fea  fmov.s fr3,@(r0,r15) */
                wrf32(r0 + r15, fr3);
                /* 8c043fec  mov.l @(4,r15),r3 */
                r3 = rd32(r15 + 4u);
                /* 8c043fee  mov.l @(4,r15),r10 */
                r10 = rd32(r15 + 4u);
                /* 8c043ff0  mov.l @(16,r3),r2 */
                r2 = rd32(r3 + 16u);
                /* 8c043ff2  mov.l @(4,r10),r10 */
                r10 = rd32(r10 + 4u);
                /* 8c043ff4  mov.l @(36,r15),r9 */
                r9 = rd32(r15 + 36u);
                /* 8c043ff6  cmp/ge r2,r10 */
                /* 8c043ff8  bt 0x8c0440d8 */
                if ((s32)r10 < (s32)r2) {
                    do {
                        /* 8c043ffa  mov #24,r0 */
                        /* 8c043ffc  fmov.s @(r0,r15),fr3 */
                        fr3 = rdf32(r15 + 0x18u);
                        /* 8c043ffe  mov.w @(0x8c044024),r0 */
                        r0 = 0x98u;
                        /* 8c044000  fmov.s fr3,@(r0,r15) */
                        wrf32(r0 + r15, fr3);
                        /* 8c044002  mov.l @(4,r15),r12 */
                        r12 = rd32(r15 + 4u);
                        /* 8c044004  mov.l @(4,r15),r3 */
                        r3 = rd32(r15 + 4u);
                        /* 8c044006  mov.l @r12,r12 */
                        r12 = rd32(r12);
                        /* 8c044008  mov.l @(12,r3),r2 */
                        /* 8c04400a  cmp/ge r2,r12 */
                        /* 8c04400c  bt 0x8c0440b8 */
                        if ((s32)r12 < (s32)rd32(r3 + 12u)) {
                            do {
                                /* 8c04400e  mov r12,r4 */
                                /* 8c044010  add r8,r4 */
                                /* 8c044012  add r9,r4 */
                                r4 = (r12 + r8) + r9;
                                /* 8c044014  mov r4,r5 */
                                r5 = r4;
                                /* 8c044016  bra 0x8c04403c; 8c044018  nop */
                                /* 8c04403c  shll r5 */
                                r5 <<= 1;
                                /* 8c04403e  mov r4,r3 */
                                /* 8c044040  add r3,r5 */
                                r5 += r4;
                                /* 8c044042  mov.w @(0x8c04414c),r3 */
                                /* 8c044044  mov.l @(20,r15),r2 */
                                r2 = rd32(r15 + 20u);
                                /* 8c044046  shll2 r5 */
                                r5 <<= 2;
                                /* 8c044048  add r15,r3 */
                                r3 = 0x98u + r15;
                                /* 8c04404a  add r2,r5 */
                                r5 += r2;
                                /* 8c04404c  mov.l @r3,r1 */
                                r1 = rd32(r3);
                                /* 8c04404e  mov r15,r2 */
                                /* 8c044050  add #72,r2 */
                                r2 = r15 + 72u;
                                /* 8c044052  mov.l @(4,r3),r0 */
                                r0 = rd32(r3 + 4u);
                                /* 8c044054  mov r5,r11 */
                                /* 8c044056  mov.l @(8,r5),r13 */
                                r13 = rd32(r5 + 8u);
                                /* 8c044058  add #8,r11 */
                                r11 = r5 + 8u;
                                /* 8c04405a  mov.l r1,@r2 */
                                wr32(r2, r1);
                                /* 8c04405c  tst r13,r13 */
                                t = r13 == 0;
                                /* 8c04405e  mov.l r0,@(4,r2) */
                                wr32(r2 + 4u, r0);
                                /* 8c044060  mov.l @(8,r3),r1 */
                                r1 = rd32(r3 + 8u);
                                /* 8c044062  bt/s 0x8c04409e; 8c044064  mov.l r1,@(8,r2) */
                                wr32(r2 + 8u, r1);
                                if (!t) {
                                    do {
                                        /* 8c044066  mov.l @(8,r15),r2 */
                                        /* 8c044068  mov.l @(4,r13),r1 */
                                        /* 8c04406a  mov.l @(4,r2),r3 */
                                        /* 8c04406c  cmp/eq r3,r1 */
                                        /* 8c04406e  bf 0x8c044096 */
                                        if (rd32(r13 + 4u) == rd32(rd32(r15 + 8u) + 4u)) {
                                            /* 8c044070  mov r15,r5 */
                                            /* 8c044072  mov.l @(12,r15),r0 */
                                            r0 = rd32(r15 + 12u);
                                            /* 8c044074  mov r15,r4 */
                                            r4 = r15;
                                            /* 8c044076  add #52,r5 */
                                            r5 = r15 + 52u;
                                            /* 8c044078  jsr @r0; 8c04407a  add #68,r4 */
                                            r4 += 68u;
                                            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                            a.r[0] = r4;
                                            a.r[1] = r5;
                                            a.r[2] = r6;
                                            a.r[3] = r7;
                                            a.fr[0] = fr4;
                                            a.fr[1] = fr5;
                                            r0 = tc_call(r0, &a);
                                            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                            /* 8c04407c  tst r0,r0 */
                                            /* 8c04407e  bf 0x8c04409e */
                                            if (r0 != 0) break;
                                            /* 8c044080  mov #0,r2 */
                                            /* 8c044082  mov.l r2,@(8,r13) */
                                            wr32(r13 + 8u, 0x0u);
                                            /* 8c044084  mov #88,r0 */
                                            /* 8c044086  mov.l @r13,r3 */
                                            /* 8c044088  mov.l r3,@r11 */
                                            wr32(r11, rd32(r13));
                                            /* 8c04408a  mov.l @r15,r2 */
                                            r2 = rd32(r15);
                                            /* 8c04408c  mov.l @(r0,r2),r3 */
                                            /* 8c04408e  add #-1,r3 */
                                            /* 8c044090  mov.l r3,@(r0,r2) */
                                            wr32(r2 + 0x58u, (rd32(r2 + 0x58u) - 1u));
                                            /* 8c044092  bra 0x8c04409e; 8c044094  nop */
                                            break;
                                        }
                                        /* 8c044096  mov r13,r11 */
                                        r11 = r13;
                                        /* 8c044098  mov.l @r13,r13 */
                                        r13 = rd32(r13);
                                        /* 8c04409a  tst r13,r13 */
                                        /* 8c04409c  bf 0x8c044066 */
                                    } while (r13 != 0);
                                }
                                /* 8c04409e  mov.l @r15,r2 */
                                r2 = rd32(r15);
                                /* 8c0440a0  mov #36,r0 */
                                /* 8c0440a2  add #1,r12 */
                                r12 += 1u;
                                /* 8c0440a4  fmov.s @(r0,r2),fr3 */
                                fr3 = rdf32(r2 + 0x24u);
                                /* 8c0440a6  mov.w @(0x8c04414c),r0 */
                                /* 8c0440a8  fmov.s @(r0,r15),fr2 */
                                fr2 = rdf32(r15 + 0x98u);
                                /* 8c0440aa  mov.w @(0x8c04414c),r0 */
                                r0 = 0x98u;
                                /* 8c0440ac  fadd fr3,fr2 */
                                fr2 = fr2 + fr3;
                                /* 8c0440ae  fmov.s fr2,@(r0,r15) */
                                wrf32(r0 + r15, fr2);
                                /* 8c0440b0  mov.l @(4,r15),r3 */
                                /* 8c0440b2  mov.l @(12,r3),r2 */
                                r2 = rd32(rd32(r15 + 4u) + 12u);
                                /* 8c0440b4  cmp/ge r2,r12 */
                                /* 8c0440b6  bf 0x8c04400e */
                            } while ((s32)r12 < (s32)r2);
                        }
                        /* 8c0440b8  mov.l @r15,r2 */
                        r2 = rd32(r15);
                        /* 8c0440ba  mov #40,r0 */
                        /* 8c0440bc  add #1,r10 */
                        r10 += 1u;
                        /* 8c0440be  fmov.s @(r0,r2),fr3 */
                        fr3 = rdf32(r2 + 0x28u);
                        /* 8c0440c0  mov.w @(0x8c04414e),r0 */
                        /* 8c0440c2  fmov.s @(r0,r15),fr2 */
                        fr2 = rdf32(r15 + 0x9cu);
                        /* 8c0440c4  mov.w @(0x8c04414e),r0 */
                        r0 = 0x9cu;
                        /* 8c0440c6  fadd fr3,fr2 */
                        fr2 = fr2 + fr3;
                        /* 8c0440c8  fmov.s fr2,@(r0,r15) */
                        wrf32(r0 + r15, fr2);
                        /* 8c0440ca  mov.l @r15,r3 */
                        /* 8c0440cc  mov.l @(60,r3),r2 */
                        r2 = rd32(rd32(r15) + 60u);
                        /* 8c0440ce  mov.l @(4,r15),r3 */
                        r3 = rd32(r15 + 4u);
                        /* 8c0440d0  add r2,r9 */
                        r9 += r2;
                        /* 8c0440d2  mov.l @(16,r3),r2 */
                        /* 8c0440d4  cmp/ge r2,r10 */
                        /* 8c0440d6  bf 0x8c043ffa */
                    } while ((s32)r10 < (s32)rd32(r3 + 16u));
                }
                /* 8c0440d8  mov #44,r0 */
                /* 8c0440da  mov.l @(16,r15),r1 */
                /* 8c0440dc  add #1,r1 */
                /* 8c0440de  mov.l r1,@(16,r15) */
                wr32(r15 + 16u, (rd32(r15 + 16u) + 1u));
                /* 8c0440e0  mov.l @r15,r3 */
                /* 8c0440e2  fmov.s @(r0,r3),fr3 */
                fr3 = rdf32(rd32(r15) + 0x2cu);
                /* 8c0440e4  mov.w @(0x8c044150),r0 */
                /* 8c0440e6  fmov.s @(r0,r15),fr2 */
                fr2 = rdf32(r15 + 0xa0u);
                /* 8c0440e8  mov.w @(0x8c044150),r0 */
                r0 = 0xa0u;
                /* 8c0440ea  fadd fr3,fr2 */
                fr2 = fr2 + fr3;
                /* 8c0440ec  fmov.s fr2,@(r0,r15) */
                wrf32(r0 + r15, fr2);
                /* 8c0440ee  mov.l @(28,r15),r3 */
                r3 = rd32(r15 + 28u);
                /* 8c0440f0  mov.l @(4,r15),r2 */
                r2 = rd32(r15 + 4u);
                /* 8c0440f2  add r3,r8 */
                r8 += r3;
                /* 8c0440f4  mov.l @(16,r15),r1 */
                /* 8c0440f6  mov.l @(20,r2),r3 */
                /* 8c0440f8  cmp/ge r3,r1 */
                /* 8c0440fa  bt 0x8c044100 */
                if ((s32)rd32(r15 + 16u) >= (s32)rd32(r2 + 20u)) break;
                /* 8c0440fc  bra 0x8c043fe4; 8c0440fe  nop */
            }
        } else {
            /* 8c043fe0  bra 0x8c044100; 8c043fe2  nop */
        }
    } while (0);
    /* 8c044100  mov.w @(0x8c044152),r1 */
    /* 8c044102  add r1,r15 */
    r15 += 0xa4u;
    /* 8c044104  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c044106  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c044108  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c04410a  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c04410c  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c04410e  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c044110  rts; 8c044112  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
