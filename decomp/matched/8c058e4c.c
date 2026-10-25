#include "tc_rt.h"

s32 fn_8c058e4c(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_s0, u32 param_s1)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0, arg_s0 = 0, arg_s1 = 0, arg_s2 = 0, arg_s3 = 0, arg_s4 = 0, arg_s5 = 0, arg_s6 = 0, fl_ = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_s0;
    (void)param_s1;
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r7 = (u32)param_4;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)arg_s0; (void)arg_s1; (void)arg_s2; (void)arg_s3; (void)arg_s4; (void)arg_s5; (void)arg_s6; (void)fl_; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c058e4c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c058e4e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c058e50  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c058e52  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c058e54  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c058e56  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c058e58  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c058e5a  mov.w @(0x8c058f74),r0 */
    /* 8c058e5c  add r0,r15 */
    r15 += 0xfffffef0u;
    /* 8c058e5e  mov.l @(0x8c058f7c),r2 */
    /* 8c058e60  mov r6,r10 */
    r10 = r6;
    /* 8c058e62  mov.l @(0x8c058f80),r1 */
    /* 8c058e64  mov.l r4,@(8,r15) */
    wr32(r15 + 8u, r4);
    /* 8c058e66  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, r5);
    /* 8c058e68  mov.l r7,@r15 */
    wr32(r15, r7);
    /* 8c058e6a  mov.l @r2,r3 */
    r3 = rd32(0x8c0a77f8u);
    /* 8c058e6c  jsr @r1; 8c058e6e  mov.l r3,@(12,r15) */
    wr32(r15 + 12u, r3);
    sh4_set_r(10, r10);
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.s[6] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c07d002u, &a);
    /* 8c058e70  mov.l @(0x8c058f84),r3 */
    /* 8c058e72  jsr @r3; 8c058e74  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.s[6] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c077da8u, &a);
    /* 8c058e76  mov.l @(0x8c058f88),r1 */
    /* 8c058e78  jsr @r1; 8c058e7a  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.s[6] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c04d1feu, &a);
    /* 8c058e7c  mov.l @(0x8c058f90),r3 */
    /* 8c058e7e  mov #21,r6 */
    /* 8c058e80  mov.l @(0x8c058f94),r2 */
    /* 8c058e82  mov.l @(8,r15),r5 */
    r5 = rd32(r15 + 8u);
    /* 8c058e84  mov.l r3,@-r15 */
    r15 -= 4u;
    wr32(r15, 0xffcfcf27u);
    /* 8c058e86  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, 0xff7b7bdbu);
    /* 8c058e88  mov.l @(0x8c058f98),r1 */
    /* 8c058e8a  mov.l @(0x8c058f8c),r4 */
    /* 8c058e8c  mov.w @(0x8c058f76),r7 */
    /* 8c058e8e  mov.l r5,@-r15 */
    r15 -= 4u;
    wr32(r15, r5);
    /* 8c058e90  jsr @r1; 8c058e92  mov #32,r5 */
    r5 = 0x20u;
    arg_s0 = rd32(r15);
    arg_s1 = rd32(r15 + 4u);
    arg_s2 = rd32(r15 + 8u);
    a.r[0] = 0x8c0fcf4cu;
    a.r[1] = 0x20u;
    a.r[2] = 0x15u;
    a.r[3] = 0x142u;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.s[0] = arg_s0;
    a.s[1] = arg_s1;
    a.s[2] = arg_s2;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.s[6] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c07a718u, &a);
    /* 8c058e94  mova @(0x8c058f9c),r0 */
    /* 8c058e96  mov.l @(0x8c058fa0),r3 */
    /* 8c058e98  mov.l @(0x8c058f8c),r4 */
    /* 8c058e9a  fmov.s @r0,fr5 */
    fr5 = rdf32(0x8c058f9cu);
    /* 8c058e9c  jsr @r3; 8c058e9e  fmov fr5,fr4 */
    fr4 = fr5;
    a.r[0] = 0x8c0fcf4cu;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.s[0] = 0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.s[6] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c07c964u, &a);
    r10 = sh4_r(10);
    /* 8c058ea0  mov.w @(0x8c058f78),r0 */
    /* 8c058ea2  mov #0,r6 */
    /* 8c058ea4  mov.l @(0x8c058fa4),r1 */
    /* 8c058ea6  mov #1,r7 */
    r7 = 0x1u;
    /* 8c058ea8  mov.l @(r0,r15),r2 */
    r2 = rd32(r15 + 0x13cu);
    /* 8c058eaa  mov.w @(0x8c058f78),r0 */
    /* 8c058eac  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, r2);
    /* 8c058eae  mov.l @(r0,r15),r3 */
    r3 = rd32(r15 + 0x13cu);
    /* 8c058eb0  mov.l @(0x8c058f8c),r4 */
    /* 8c058eb2  mov.l r3,@-r15 */
    r15 -= 4u;
    wr32(r15, r3);
    /* 8c058eb4  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c058eb6  mov.l @(28,r15),r3 */
    r3 = rd32(r15 + 28u);
    /* 8c058eb8  mov.l r3,@-r15 */
    r15 -= 4u;
    wr32(r15, r3);
    /* 8c058eba  mov #18,r3 */
    /* 8c058ebc  mov.l @(28,r15),r2 */
    r2 = rd32(r15 + 28u);
    /* 8c058ebe  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, r2);
    /* 8c058ec0  mov #32,r2 */
    /* 8c058ec2  mov.l r3,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x12u);
    /* 8c058ec4  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x20u);
    /* 8c058ec6  jsr @r1; 8c058ec8  mov r7,r5 */
    r5 = r7;
    arg_s0 = rd32(r15);
    arg_s1 = rd32(r15 + 4u);
    arg_s2 = rd32(r15 + 8u);
    arg_s3 = rd32(r15 + 12u);
    arg_s4 = rd32(r15 + 16u);
    arg_s5 = rd32(r15 + 20u);
    arg_s6 = rd32(r15 + 24u);
    a.r[0] = 0x8c0fcf4cu;
    a.r[1] = 0x1u;
    a.r[2] = 0x0u;
    a.r[3] = 0x1u;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.s[0] = arg_s0;
    a.s[1] = arg_s1;
    a.s[2] = arg_s2;
    a.s[3] = arg_s3;
    a.s[4] = arg_s4;
    a.s[5] = arg_s5;
    a.s[6] = arg_s6;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c059f74u, &a);
    /* 8c058eca  mov.l @(0x8c058fa8),r3 */
    /* 8c058ecc  mov #2,r6 */
    /* 8c058ece  mov.l @(0x8c058f94),r2 */
    /* 8c058ed0  mov #15,r5 */
    /* 8c058ed2  mov.l r3,@(44,r15) */
    wr32(r15 + 44u, 0x8c0a0974u);
    /* 8c058ed4  mov.w @(0x8c058f7a),r3 */
    /* 8c058ed6  mov.l @(0x8c058fac),r7 */
    /* 8c058ed8  mov.l r3,@-r15 */
    r15 -= 4u;
    wr32(r15, 0xffffff57u);
    /* 8c058eda  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, 0xff7b7bdbu);
    /* 8c058edc  mov.l @(52,r15),r1 */
    r1 = rd32(r15 + 52u);
    /* 8c058ede  mov.l @(0x8c058f8c),r4 */
    /* 8c058ee0  mov.l r1,@-r15 */
    r15 -= 4u;
    wr32(r15, r1);
    /* 8c058ee2  mov.l r7,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x200000c0u);
    /* 8c058ee4  mov #19,r7 */
    /* 8c058ee6  mov.l r6,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x2u);
    /* 8c058ee8  mov #16,r6 */
    /* 8c058eea  mov.l @(0x8c058fb0),r1 */
    /* 8c058eec  mov.l r5,@-r15 */
    r15 -= 4u;
    wr32(r15, 0xfu);
    /* 8c058eee  jsr @r1; 8c058ef0  mov #3,r5 */
    r5 = 0x3u;
    arg_s0 = rd32(r15);
    arg_s1 = rd32(r15 + 4u);
    arg_s2 = rd32(r15 + 8u);
    arg_s3 = rd32(r15 + 12u);
    arg_s4 = rd32(r15 + 16u);
    arg_s5 = rd32(r15 + 20u);
    a.r[0] = 0x8c0fcf4cu;
    a.r[1] = 0x3u;
    a.r[2] = 0x10u;
    a.r[3] = 0x13u;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.s[0] = arg_s0;
    a.s[1] = arg_s1;
    a.s[2] = arg_s2;
    a.s[3] = arg_s3;
    a.s[4] = arg_s4;
    a.s[5] = arg_s5;
    a.s[6] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c07989cu, &a);
    /* 8c058ef2  mov.w @(0x8c058f7a),r3 */
    /* 8c058ef4  mov #19,r7 */
    /* 8c058ef6  mov.l @(0x8c058fb4),r2 */
    /* 8c058ef8  mov.l @(0x8c058fb8),r1 */
    /* 8c058efa  mov.l r3,@-r15 */
    r15 -= 4u;
    wr32(r15, 0xffffff57u);
    /* 8c058efc  mov.l @(0x8c058fac),r3 */
    /* 8c058efe  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, 0xffc70000u);
    /* 8c058f00  mov #2,r2 */
    /* 8c058f02  mov.l r1,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x8c0a097cu);
    /* 8c058f04  mov r2,r5 */
    /* 8c058f06  mov.l r3,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x200000c0u);
    /* 8c058f08  mov #16,r3 */
    /* 8c058f0a  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x2u);
    /* 8c058f0c  mov.l @(0x8c058f8c),r4 */
    /* 8c058f0e  mov.l @(0x8c058fb0),r2 */
    /* 8c058f10  mov.l r3,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x10u);
    /* 8c058f12  jsr @r2; 8c058f14  mov #0,r6 */
    r6 = 0x0u;
    arg_s0 = rd32(r15);
    arg_s1 = rd32(r15 + 4u);
    arg_s2 = rd32(r15 + 8u);
    arg_s3 = rd32(r15 + 12u);
    arg_s4 = rd32(r15 + 16u);
    arg_s5 = rd32(r15 + 20u);
    a.r[0] = 0x8c0fcf4cu;
    a.r[1] = 0x2u;
    a.r[2] = 0x0u;
    a.r[3] = 0x13u;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.s[0] = arg_s0;
    a.s[1] = arg_s1;
    a.s[2] = arg_s2;
    a.s[3] = arg_s3;
    a.s[4] = arg_s4;
    a.s[5] = arg_s5;
    a.s[6] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c07989cu, &a);
    /* 8c058f16  fldi1 fr3 */
    fr3 = 1.0f;
    /* 8c058f18  fadd fr3,fr3 */
    fr3 = fr3 + fr3;
    /* 8c058f1a  mov.l @(0x8c058fc0),r3 */
    /* 8c058f1c  mov #120,r0 */
    /* 8c058f1e  mov.l @(0x8c058fc4),r2 */
    /* 8c058f20  mov #10,r6 */
    r6 = 0xau;
    /* 8c058f22  mov.l @(0x8c058fc8),r1 */
    /* 8c058f24  mov.l @(0x8c058fbc),r4 */
    /* 8c058f26  mov.l @(0x8c058f8c),r5 */
    /* 8c058f28  mov.l r4,@(r0,r5) */
    wr32(0x8c0fcfc4u, 0x8c058d64u);
    /* 8c058f2a  fmov.s @r3,fr2 */
    /* 8c058f2c  fmov.s @r2,fr1 */
    /* 8c058f2e  fmul fr3,fr2 */
    /* 8c058f30  mov.l @(0x8c058f8c),r4 */
    /* 8c058f32  fdiv fr2,fr1 */
    /* 8c058f34  ftrc fr1,fpul */
    fpul = (u32)sh4_ftrc((rdf32(0x8c0fc434u) / (rdf32(0x8c0fcdfcu) * fr3)));
    /* 8c058f36  sts fpul,r3 */
    r3 = fpul;
    /* 8c058f38  mov.l r3,@-r15 */
    r15 -= 4u;
    wr32(r15, r3);
    /* 8c058f3a  fmov.s @r1,fr2 */
    /* 8c058f3c  mov.l @(0x8c058fcc),r3 */
    /* 8c058f3e  fmul fr3,fr2 */
    fr2 = rdf32(0x8c0fcdf8u) * fr3;
    /* 8c058f40  mov.l @(0x8c058fd0),r1 */
    r1 = 0x8c07c83au;
    /* 8c058f42  fmov.s @r3,fr3 */
    /* 8c058f44  fdiv fr2,fr3 */
    /* 8c058f46  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc((rdf32(0x8c0fc430u) / fr2));
    /* 8c058f48  sts fpul,r7 */
    r7 = fpul;
    /* 8c058f4a  jsr @r1; 8c058f4c  mov #6,r5 */
    r5 = 0x6u;
    arg_s0 = rd32(r15);
    a.r[0] = 0x8c0fcf4cu;
    a.r[1] = 0x6u;
    a.r[2] = 0xau;
    a.r[3] = r7;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.s[0] = arg_s0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.s[6] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c07c83au, &a);
    /* 8c058f4e  mov.l @(0x8c058fd4),r3 */
    /* 8c058f50  mov.l @(0x8c058f8c),r4 */
    r4 = 0x8c0fcf4cu;
    /* 8c058f52  jsr @r3; 8c058f54  add #92,r15 */
    r15 += 92u;
    a.r[0] = 0x8c0fcf4cu;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.s[6] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c07c8d8u, &a);
    /* 8c058f56  mov.l @(0x8c058f7c),r3 */
    /* 8c058f58  mov #1,r2 */
    /* 8c058f5a  mov.l @(0x8c058fd8),r8 */
    r8 = 0x8c0fc48cu;
    /* 8c058f5c  mov.l r2,@r3 */
    wr32(0x8c0a77f8u, 0x1u);
    /* 8c058f5e  mov.l @r8,r2 */
    r2 = rd32(0x8c0fc48cu);
    /* 8c058f60  mov.l @(0x8c058fdc),r9 */
    r9 = 0x8c04f1feu;
    /* 8c058f62  tst r2,r2 */
    /* 8c058f64  bt 0x8c058f70 */
    if (r2 != 0) {
        do {
            /* 8c058f66  jsr @r9; 8c058f68  nop */
            sh4_set_r(8, r8); sh4_set_r(9, r9);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            a.s[1] = rd32(r15 + 4u);
            a.s[2] = rd32(r15 + 8u);
            a.s[3] = rd32(r15 + 12u);
            a.s[4] = rd32(r15 + 16u);
            a.s[5] = rd32(r15 + 20u);
            a.s[6] = rd32(r15 + 24u);
            a.rlo[0] = r0;
            a.rlo[1] = r1;
            r0 = tc_call(r9, &a);
            r8 = sh4_r(8); r9 = sh4_r(9);
            /* 8c058f6a  mov.l @r8,r3 */
            /* 8c058f6c  tst r3,r3 */
            /* 8c058f6e  bf 0x8c058f66 */
        } while (rd32(r8) != 0);
    }
    /* 8c058f70  bra 0x8c059138; 8c058f72  mov #-1,r11 */
    r11 = 0xffffffffu;
    for (;;) {
        /* 8c059138  cmp/pz r11 */
        /* 8c05913a  bt 0x8c059140 */
        if ((s32)r11 >= 0) {
            fl_ = 2u;
            break;
        }
        /* 8c05913c  bra 0x8c058fe0; 8c05913e  nop */
        /* 8c058fe0  jsr @r9; 8c058fe2  nop */
        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(11, r11);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        a.s[2] = rd32(r15 + 8u);
        a.s[3] = rd32(r15 + 12u);
        a.s[4] = rd32(r15 + 16u);
        a.s[5] = rd32(r15 + 20u);
        a.s[6] = rd32(r15 + 24u);
        a.rlo[0] = r0;
        a.rlo[1] = r1;
        r0 = tc_call(r9, &a);
        /* 8c058fe4  mov.l @(0x8c059084),r13 */
        r13 = 0x8c07c2b4u;
        /* 8c058fe6  jsr @r13; 8c058fe8  mov #0,r4 */
        r4 = 0x0u;
        sh4_set_r(13, r13);
        a.r[0] = 0x0u;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.s[6] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c07c2b4u, &a);
        r11 = sh4_r(11);
        /* 8c058fea  mov.l @(0x8c059088),r5 */
        /* 8c058fec  mov r0,r7 */
        r7 = r0;
        /* 8c058fee  mov.l @r5,r6 */
        r6 = rd32(0x8c1128c4u);
        /* 8c058ff0  tst r6,r6 */
        t = r6 == 0;
        /* 8c058ff2  bt/s 0x8c058ffa; 8c058ff4  mov #0,r4 */
        r4 = 0x0u;
        if (t) {
            /* 8c058ffa  mov r4,r5 */
            r5 = r4;
        } else {
            /* 8c058ff6  bra 0x8c058ffc; 8c058ff8  mov.l @(24,r6),r5 */
            r5 = rd32(r6 + 24u);
        }
        /* 8c058ffc  mov.l @(0x8c05908c),r6 */
        r6 = 0x8c0fc0c4u;
        /* 8c058ffe  mov.l @r6,r3 */
        /* 8c059000  tst r3,r3 */
        /* 8c059002  bt 0x8c059008 */
        if (rd32(0x8c0fc0c4u) != 0) {
            /* 8c059004  bra 0x8c059174; 8c059006  mov #0,r0 */
            r0 = 0x0u;
            fl_ = 1u;
            break;
        }
        /* 8c059008  mov r7,r0 */
        r0 = r7;
        /* 8c05900a  nop */
        /* 8c05900c  cmp/eq #1,r0 */
        /* 8c05900e  bt 0x8c05902a */
        do {
            if (r7 == 0x1u) {
                /* 8c05902a  mov.w @(0x8c059082),r4 */
                r4 = 0x2000u;
                /* 8c05902c  tst r4,r5 */
                /* 8c05902e  bt 0x8c05911e */
                if ((r5 & 0x2000u) == 0) break;
            } else {
                /* 8c059010  cmp/eq #2,r0 */
                /* 8c059012  bt 0x8c059030 */
                if (r0 != 0x2u) {
                    /* 8c059014  cmp/eq #3,r0 */
                    /* 8c059016  bf 0x8c05901c */
                    if (r0 != 0x3u) {
                        /* 8c05901c  mov.l @(0x8c059090),r1 */
                        r1 = 0x70000000u;
                        /* 8c05901e  cmp/eq r1,r0 */
                        /* 8c059020  bf 0x8c059026 */
                        if (r0 != 0x70000000u) {
                            /* 8c059026  bra 0x8c05911e; 8c059028  nop */
                            break;
                        }
                        /* 8c059022  bra 0x8c05911c; 8c059024  nop */
                    } else {
                        /* 8c059018  bra 0x8c05911c; 8c05901a  nop */
                    }
                    /* 8c05911c  mov r4,r11 */
                    r11 = r4;
                    break;
                }
            }
            /* 8c059030  mov.l @(0x8c059098),r3 */
            /* 8c059032  mov.l @(0x8c059094),r4 */
            r4 = 0x8c0fcf4cu;
            /* 8c059034  jsr @r3; 8c059036  nop */
            a.r[0] = 0x8c0fcf4cu;
            a.r[1] = 0;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.s[0] = 0;
            a.s[1] = 0;
            a.s[2] = 0;
            a.s[3] = 0;
            a.s[4] = 0;
            a.s[5] = 0;
            a.s[6] = 0;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c05a7dcu, &a);
            r11 = sh4_r(11);
            /* 8c059038  mov r0,r13 */
            r13 = r0;
            /* 8c05903a  tst r13,r13 */
            /* 8c05903c  bt 0x8c05911e */
            if (r0 != 0) {
                /* 8c05903e  mov.l @(0x8c059094),r4 */
                /* 8c059040  bsr 0x8c058dca; 8c059042  nop */
                sh4_set_r(13, r13);
                a.r[0] = 0x8c0fcf4cu;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                a.s[2] = 0;
                a.s[3] = 0;
                a.s[4] = 0;
                a.s[5] = 0;
                a.s[6] = 0;
                a.rlo[0] = 0;
                a.rlo[1] = 0;
                r0 = tc_call(0x8c058dcau, &a);
                r10 = sh4_r(10); r13 = sh4_r(13);
                /* 8c059044  mov.l @r15,r0 */
                /* 8c059046  tst #0x02,r0 */
                t = (rd32(r15) & 0x02u) == 0;
                /* 8c059048  bt/s 0x8c0590b0; 8c05904a  mov #1,r12 */
                r12 = 0x1u;
                if (t) {
                    /* 8c0590b0  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c0590b2  mov #4,r4 */
                    r4 = 0x4u;
                    /* 8c0590b4  tst r4,r3 */
                    /* 8c0590b6  bt 0x8c059110 */
                    if ((r3 & 0x4u) == 0) {
                        /* 8c059110  mov.l @(0x8c059190),r3 */
                        /* 8c059112  mov r13,r1 */
                        r1 = r13;
                        /* 8c059114  jsr @r3; 8c059116  mov r10,r0 */
                        r0 = r10;
                        sh4_set_r(12, r12);
                        a.r[0] = 0;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.s[0] = 0;
                        a.s[1] = 0;
                        a.s[2] = 0;
                        a.s[3] = 0;
                        a.s[4] = 0;
                        a.s[5] = 0;
                        a.s[6] = 0;
                        a.rlo[0] = r10;
                        a.rlo[1] = r13;
                        r0 = tc_call(0x8c067e88u, &a);
                        r12 = sh4_r(12);
                        /* 8c059118  bra 0x8c05911e; 8c05911a  mov r12,r11 */
                        r11 = r12;
                    } else {
                        /* 8c0590b8  mov.l @(0x8c05918c),r3 */
                        /* 8c0590ba  jsr @r3; 8c0590bc  mov r13,r4 */
                        r4 = r13;
                        sh4_set_r(12, r12);
                        a.r[0] = r13;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.s[0] = 0;
                        a.s[1] = 0;
                        a.s[2] = 0;
                        a.s[3] = 0;
                        a.s[4] = 0;
                        a.s[5] = 0;
                        a.s[6] = 0;
                        a.rlo[0] = 0;
                        a.rlo[1] = 0;
                        r0 = tc_call(0x8c04d07au, &a);
                        r10 = sh4_r(10); r13 = sh4_r(13);
                        /* 8c0590be  tst r0,r0 */
                        /* 8c0590c0  bt 0x8c059104 */
                        if (r0 == 0) {
                            /* 8c059104  mov.l @(0x8c059190),r3 */
                            /* 8c059106  mov r13,r1 */
                            r1 = r13;
                            /* 8c059108  jsr @r3; 8c05910a  mov r10,r0 */
                            r0 = r10;
                            a.r[0] = 0;
                            a.r[1] = 0;
                            a.r[2] = 0;
                            a.r[3] = 0;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.s[0] = 0;
                            a.s[1] = 0;
                            a.s[2] = 0;
                            a.s[3] = 0;
                            a.s[4] = 0;
                            a.s[5] = 0;
                            a.s[6] = 0;
                            a.rlo[0] = r10;
                            a.rlo[1] = r13;
                            r0 = tc_call(0x8c067e88u, &a);
                            r12 = sh4_r(12);
                            /* 8c05910c  bra 0x8c05911e; 8c05910e  mov r12,r11 */
                            r11 = r12;
                        } else {
                            /* 8c0590c2  mov.l @(0x8c059190),r3 */
                            /* 8c0590c4  mov r15,r0 */
                            /* 8c0590c6  mov r13,r1 */
                            r1 = r13;
                            /* 8c0590c8  add #16,r0 */
                            r0 = r15 + 16u;
                            /* 8c0590ca  jsr @r3; 8c0590cc  nop */
                            a.r[0] = 0;
                            a.r[1] = 0;
                            a.r[2] = 0;
                            a.r[3] = 0;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.s[0] = 0;
                            a.s[1] = 0;
                            a.s[2] = 0;
                            a.s[3] = 0;
                            a.s[4] = 0;
                            a.s[5] = 0;
                            a.s[6] = 0;
                            a.rlo[0] = r0;
                            a.rlo[1] = r13;
                            r0 = tc_call(0x8c067e88u, &a);
                            /* 8c0590ce  mov.l @(0x8c059198),r2 */
                            /* 8c0590d0  mov r15,r4 */
                            r4 = r15;
                            /* 8c0590d2  mov.l @(0x8c059194),r5 */
                            /* 8c0590d4  jsr @r2; 8c0590d6  add #16,r4 */
                            r4 += 16u;
                            a.r[0] = r4;
                            a.r[1] = 0x8c0a0990u;
                            a.r[2] = 0;
                            a.r[3] = 0;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.s[0] = 0;
                            a.s[1] = 0;
                            a.s[2] = 0;
                            a.s[3] = 0;
                            a.s[4] = 0;
                            a.s[5] = 0;
                            a.s[6] = 0;
                            a.rlo[0] = 0;
                            a.rlo[1] = 0;
                            r0 = tc_call(0x8c0682e4u, &a);
                            /* 8c0590d8  mov.l @(0x8c0591a0),r4 */
                            /* 8c0590da  mov #0,r3 */
                            /* 8c0590dc  mov.l @(0x8c05919c),r6 */
                            r6 = 0x8c0a09a8u;
                            /* 8c0590de  mov r4,r5 */
                            r5 = 0x8c0a09a0u;
                            /* 8c0590e0  mov r15,r4 */
                            r4 = r15;
                            /* 8c0590e2  mov.l r3,@-r15 */
                            r15 -= 4u;
                            wr32(r15, 0x0u);
                            /* 8c0590e4  add #16,r4 */
                            r4 += 16u;
                            /* 8c0590e6  mov.l r6,@-r15 */
                            r15 -= 4u;
                            wr32(r15, 0x8c0a09a8u);
                            /* 8c0590e8  mov.l @(0x8c0591a4),r2 */
                            /* 8c0590ea  mov.l r5,@-r15 */
                            r15 -= 4u;
                            wr32(r15, 0x8c0a09a0u);
                            /* 8c0590ec  jsr @r2; 8c0590ee  mov.l r4,@-r15 */
                            r15 -= 4u;
                            wr32(r15, r4);
                            a.r[0] = r4;
                            a.r[1] = 0;
                            a.r[2] = 0;
                            a.r[3] = 0;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.s[0] = 0;
                            a.s[1] = 0;
                            a.s[2] = 0;
                            a.s[3] = 0;
                            a.s[4] = 0;
                            a.s[5] = 0;
                            a.s[6] = 0;
                            a.rlo[0] = 0;
                            a.rlo[1] = 0;
                            r0 = tc_call(0x8c0774ccu, &a);
                            r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                            /* 8c0590f0  add #16,r15 */
                            r15 += 16u;
                            /* 8c0590f2  cmp/eq #1,r0 */
                            t = r0 == 0x1u;
                            /* 8c0590f4  bf/s 0x8c05911e; 8c0590f6  mov r0,r7 */
                            r7 = r0;
                            if (t) {
                                /* 8c0590f8  mov.l @(0x8c059190),r3 */
                                /* 8c0590fa  mov r13,r1 */
                                r1 = r13;
                                /* 8c0590fc  jsr @r3; 8c0590fe  mov r10,r0 */
                                r0 = r10;
                                a.r[0] = r4;
                                a.r[1] = 0;
                                a.r[2] = 0;
                                a.r[3] = 0;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                a.s[0] = 0;
                                a.s[1] = 0;
                                a.s[2] = 0;
                                a.s[3] = 0;
                                a.s[4] = 0;
                                a.s[5] = 0;
                                a.s[6] = 0;
                                a.rlo[0] = r10;
                                a.rlo[1] = r13;
                                r0 = tc_call(0x8c067e88u, &a);
                                r12 = sh4_r(12);
                                /* 8c059100  bra 0x8c05911e; 8c059102  mov r12,r11 */
                                r11 = r12;
                            }
                        }
                    }
                } else {
                    /* 8c05904c  mov.l @(0x8c05909c),r2 */
                    /* 8c05904e  jsr @r2; 8c059050  mov r13,r4 */
                    r4 = r13;
                    sh4_set_r(12, r12);
                    a.r[0] = r13;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.s[0] = 0;
                    a.s[1] = 0;
                    a.s[2] = 0;
                    a.s[3] = 0;
                    a.s[4] = 0;
                    a.s[5] = 0;
                    a.s[6] = 0;
                    a.rlo[0] = 0;
                    a.rlo[1] = 0;
                    r0 = tc_call(0x8c04d07au, &a);
                    r10 = sh4_r(10); r13 = sh4_r(13);
                    /* 8c059052  tst r0,r0 */
                    /* 8c059054  bt 0x8c059062 */
                    if (r0 == 0) {
                        /* 8c059062  mov.l @(0x8c0590a0),r2 */
                        /* 8c059064  mov r15,r0 */
                        r0 = r15;
                        /* 8c059066  mov r13,r1 */
                        r1 = r13;
                        /* 8c059068  jsr @r2; 8c05906a  add #16,r0 */
                        r0 += 16u;
                        a.r[0] = 0;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.s[0] = 0;
                        a.s[1] = 0;
                        a.s[2] = 0;
                        a.s[3] = 0;
                        a.s[4] = 0;
                        a.s[5] = 0;
                        a.s[6] = 0;
                        a.rlo[0] = r0;
                        a.rlo[1] = r13;
                        r0 = tc_call(0x8c067e88u, &a);
                        /* 8c05906c  mov.l @(0x8c0590a8),r3 */
                        /* 8c05906e  mov r15,r4 */
                        r4 = r15;
                        /* 8c059070  mov.l @(0x8c0590a4),r5 */
                        r5 = 0x8c0a0980u;
                        /* 8c059072  jsr @r3; 8c059074  add #16,r4 */
                        r4 += 16u;
                        a.r[0] = r4;
                        a.r[1] = 0x8c0a0980u;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.s[0] = 0;
                        a.s[1] = 0;
                        a.s[2] = 0;
                        a.s[3] = 0;
                        a.s[4] = 0;
                        a.s[5] = 0;
                        a.s[6] = 0;
                        a.rlo[0] = 0;
                        a.rlo[1] = 0;
                        r0 = tc_call(0x8c0682e4u, &a);
                        /* 8c059076  mov.l @(0x8c0590ac),r13 */
                        r13 = 0x8c077286u;
                        /* 8c059078  mov r15,r4 */
                        r4 = r15;
                        /* 8c05907a  jsr @r13; 8c05907c  add #16,r4 */
                        r4 += 16u;
                        sh4_set_r(13, r13);
                        a.r[0] = r4;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.s[0] = 0;
                        a.s[1] = 0;
                        a.s[2] = 0;
                        a.s[3] = 0;
                        a.s[4] = 0;
                        a.s[5] = 0;
                        a.s[6] = 0;
                        a.rlo[0] = 0;
                        a.rlo[1] = 0;
                        r0 = tc_call(0x8c077286u, &a);
                        r11 = sh4_r(11);
                        /* 8c05907e  bra 0x8c05911e; 8c059080  nop */
                    } else {
                        /* 8c059056  mov.l @(0x8c0590a0),r2 */
                        /* 8c059058  mov r13,r1 */
                        r1 = r13;
                        /* 8c05905a  jsr @r2; 8c05905c  mov r10,r0 */
                        r0 = r10;
                        a.r[0] = 0;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.s[0] = 0;
                        a.s[1] = 0;
                        a.s[2] = 0;
                        a.s[3] = 0;
                        a.s[4] = 0;
                        a.s[5] = 0;
                        a.s[6] = 0;
                        a.rlo[0] = r10;
                        a.rlo[1] = r13;
                        r0 = tc_call(0x8c067e88u, &a);
                        r12 = sh4_r(12);
                        /* 8c05905e  bra 0x8c05911e; 8c059060  mov r12,r11 */
                        r11 = r12;
                    }
                }
            }
        } while (0);
        /* 8c05911e  mov.l @(0x8c0591a8),r13 */
        r13 = 0x8c0fc460u;
        /* 8c059120  mov.l @r13,r2 */
        r2 = rd32(0x8c0fc460u);
        /* 8c059122  jsr @r2; 8c059124  nop */
        sh4_set_r(11, r11); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        a.s[2] = rd32(r15 + 8u);
        a.s[3] = rd32(r15 + 12u);
        a.s[4] = rd32(r15 + 16u);
        a.s[5] = rd32(r15 + 20u);
        a.s[6] = rd32(r15 + 24u);
        a.rlo[0] = r0;
        a.rlo[1] = r1;
        r0 = tc_call(r2, &a);
        r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11);
        /* 8c059126  tst r0,r0 */
        /* 8c059128  bt 0x8c059138 */
        if (r0 != 0) {
            /* 8c05912a  mov.l @(0x8c0591ac),r13 */
            r13 = 0x8c07b49eu;
            /* 8c05912c  jsr @r13; 8c05912e  nop */
            sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = 0;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.s[0] = 0;
            a.s[1] = 0;
            a.s[2] = 0;
            a.s[3] = 0;
            a.s[4] = 0;
            a.s[5] = 0;
            a.s[6] = 0;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c07b49eu, &a);
            /* 8c059130  mov.l @(0x8c0591b0),r13 */
            r13 = 0x8c0fc464u;
            /* 8c059132  mov.l @r13,r2 */
            r2 = rd32(0x8c0fc464u);
            /* 8c059134  jsr @r2; 8c059136  nop */
            sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            a.s[1] = rd32(r15 + 4u);
            a.s[2] = rd32(r15 + 8u);
            a.s[3] = rd32(r15 + 12u);
            a.s[4] = rd32(r15 + 16u);
            a.s[5] = rd32(r15 + 20u);
            a.s[6] = rd32(r15 + 24u);
            a.rlo[0] = r0;
            a.rlo[1] = r1;
            r0 = tc_call(r2, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11);
        }
    }
    do {
        if (fl_ == 2u) {
            fl_ = 0u;
        } else if (fl_ == 1u) {
            fl_ = 0u;
            break;
        }
        /* 8c059140  mov.l @r8,r2 */
        /* 8c059142  tst r2,r2 */
        /* 8c059144  bt 0x8c059150 */
        if (rd32(r8) != 0) {
            do {
                /* 8c059146  jsr @r9; 8c059148  nop */
                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(11, r11);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.s[0] = rd32(r15);
                a.s[1] = rd32(r15 + 4u);
                a.s[2] = rd32(r15 + 8u);
                a.s[3] = rd32(r15 + 12u);
                a.s[4] = rd32(r15 + 16u);
                a.s[5] = rd32(r15 + 20u);
                a.s[6] = rd32(r15 + 24u);
                a.rlo[0] = r0;
                a.rlo[1] = r1;
                r0 = tc_call(r9, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11);
                /* 8c05914a  mov.l @r8,r3 */
                /* 8c05914c  tst r3,r3 */
                /* 8c05914e  bf 0x8c059146 */
            } while (rd32(r8) != 0);
        }
        /* 8c059150  mov.l @(0x8c0591b4),r4 */
        /* 8c059152  bsr 0x8c058dca; 8c059154  nop */
        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(11, r11);
        a.r[0] = 0x8c0fcf4cu;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.s[6] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c058dcau, &a);
        /* 8c059156  mov.l @(0x8c0591b8),r2 */
        /* 8c059158  mov.l @(0x8c0591b4),r4 */
        /* 8c05915a  jsr @r2; 8c05915c  nop */
        a.r[0] = 0x8c0fcf4cu;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.s[6] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c07abe0u, &a);
        /* 8c05915e  mov.l @(0x8c0591bc),r3 */
        /* 8c059160  jsr @r3; 8c059162  nop */
        a.r[0] = 0;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.s[6] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c07d068u, &a);
        /* 8c059164  mov.l @(0x8c0591c0),r2 */
        /* 8c059166  jsr @r2; 8c059168  nop */
        a.r[0] = 0;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        a.s[6] = 0;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c04d28cu, &a);
        r11 = sh4_r(11);
        /* 8c05916a  mov.l @(0x8c0591c4),r2 */
        /* 8c05916c  mov.l @(12,r15),r3 */
        /* 8c05916e  mov.l r3,@r2 */
        wr32(0x8c0a77f8u, rd32(r15 + 12u));
        /* 8c059170  mov r11,r0 */
        r0 = r11;
        /* 8c059172  nop */
    } while (0);
    /* 8c059174  mov.w @(0x8c059188),r1 */
    /* 8c059176  add r1,r15 */
    r15 += 0x110u;
    /* 8c059178  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c05917a  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c05917c  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c05917e  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c059180  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c059182  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c059184  rts; 8c059186  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return (s32)r0;
}
