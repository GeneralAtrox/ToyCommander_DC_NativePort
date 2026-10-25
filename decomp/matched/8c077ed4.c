#include "tc_rt.h"

void fn_8c077ed4(s32 param_1)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c077ed4  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c077ed6  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c077ed8  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c077eda  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c077edc  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c077ede  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c077ee0  add #-36,r15 */
    r15 -= 36u;
    /* 8c077ee2  mov #104,r0 */
    /* 8c077ee4  mov.l @(r0,r4),r13 */
    r13 = rd32(r4 + 0x68u);
    /* 8c077ee6  mov r13,r12 */
    /* 8c077ee8  mov r13,r7 */
    /* 8c077eea  shlr8 r12 */
    r12 = r13 >> 8;
    /* 8c077eec  shlr16 r7 */
    r7 = r13 >> 16;
    /* 8c077eee  mov r13,r0 */
    r0 = r13;
    /* 8c077ef0  nop */
    /* 8c077ef2  mov.w @(0x8c077f22),r6 */
    r6 = 0xe1u;
    /* 8c077ef4  extu.b r7,r2 */
    /* 8c077ef6  cmp/ge r6,r2 */
    t = (s32)(r7 & 0xffu) >= (s32)0xe1u;
    /* 8c077ef8  mov r6,r5 */
    r5 = 0xe1u;
    /* 8c077efa  bt/s 0x8c077f04; 8c077efc  add #30,r5 */
    r5 += 30u;
    if (!t) {
        /* 8c077efe  mov r7,r11 */
        r11 = r7;
        /* 8c077f00  bra 0x8c077f06; 8c077f02  add #30,r11 */
        r11 += 30u;
    } else {
        /* 8c077f04  mov r5,r11 */
        r11 = r5;
    }
    /* 8c077f06  extu.b r12,r3 */
    /* 8c077f08  cmp/ge r6,r3 */
    /* 8c077f0a  bt 0x8c077f12 */
    if ((s32)(r12 & 0xffu) < (s32)r6) {
        /* 8c077f0c  mov r12,r10 */
        r10 = r12;
        /* 8c077f0e  bra 0x8c077f14; 8c077f10  add #30,r10 */
        r10 += 30u;
    } else {
        /* 8c077f12  mov r5,r10 */
        r10 = r5;
    }
    /* 8c077f14  extu.b r0,r2 */
    /* 8c077f16  cmp/ge r6,r2 */
    t = (s32)(r0 & 0xffu) >= (s32)r6;
    /* 8c077f18  bt/s 0x8c077f24; 8c077f1a  fldi1 fr3 */
    fr3 = 1.0f;
    if (!t) {
        /* 8c077f1c  mov r0,r9 */
        r9 = r0;
        /* 8c077f1e  bra 0x8c077f26; 8c077f20  add #30,r9 */
        r9 += 30u;
    } else {
        /* 8c077f24  mov r5,r9 */
        r9 = r5;
    }
    /* 8c077f26  mov #68,r0 */
    /* 8c077f28  fldi1 fr5 */
    fr5 = 1.0f;
    /* 8c077f2a  fmov.s @(r0,r4),fr2 */
    fr2 = rdf32(r4 + 0x44u);
    /* 8c077f2c  fadd fr5,fr5 */
    fr5 = fr5 + fr5;
    /* 8c077f2e  mov.w @(0x8c07807a),r0 */
    /* 8c077f30  mov.l @(0x8c078080),r5 */
    /* 8c077f32  fneg fr3 */
    fr3 = -fr3;
    /* 8c077f34  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c077f36  fldi0 fr4 */
    fr4 = 0.0f;
    /* 8c077f38  fmov.s fr2,@r15 */
    wrf32(r15, fr2);
    /* 8c077f3a  fmov.s @(r0,r5),fr1 */
    fr1 = rdf32(0x8c0fcdf8u);
    /* 8c077f3c  mov #20,r0 */
    r0 = 0x14u;
    /* 8c077f3e  fmul fr5,fr1 */
    /* 8c077f40  fsub fr1,fr2 */
    /* 8c077f42  fadd fr4,fr2 */
    fr2 = (fr2 - (fr1 * fr5)) + fr4;
    /* 8c077f44  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c077f46  mov #72,r0 */
    /* 8c077f48  fmov.s @(r0,r4),fr2 */
    fr2 = rdf32(r4 + 0x48u);
    /* 8c077f4a  mov #8,r0 */
    r0 = 0x8u;
    /* 8c077f4c  mov.l @(0x8c078084),r4 */
    r4 = 0x8c0fc430u;
    /* 8c077f4e  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c077f50  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c077f52  mov.w @(0x8c07807c),r0 */
    /* 8c077f54  fmov.s @(r0,r5),fr3 */
    fr3 = rdf32(0x8c0fcdfcu);
    /* 8c077f56  mov #4,r0 */
    r0 = 0x4u;
    /* 8c077f58  fmul fr5,fr3 */
    /* 8c077f5a  fsub fr3,fr2 */
    fr2 = fr2 - (fr3 * fr5);
    /* 8c077f5c  fldi1 fr3 */
    /* 8c077f5e  fneg fr3 */
    fr3 = -(1.0f);
    /* 8c077f60  fadd fr4,fr2 */
    fr2 = fr2 + fr4;
    /* 8c077f62  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c077f64  mov #4,r0 */
    /* 8c077f66  fmov.s @(r0,r4),fr5 */
    fr5 = rdf32(0x8c0fc434u);
    /* 8c077f68  fmov.s @r4,fr6 */
    fr6 = rdf32(0x8c0fc430u);
    /* 8c077f6a  fadd fr3,fr5 */
    fr5 = fr5 + fr3;
    /* 8c077f6c  mov.l @(0x8c078090),r1 */
    r1 = 0x8c110e04u;
    /* 8c077f6e  fadd fr3,fr6 */
    fr6 = fr6 + fr3;
    /* 8c077f70  mov.l @(0x8c078088),r3 */
    r3 = 0x8c110dfcu;
    /* 8c077f72  fmov fr4,fr7 */
    fr7 = fr4;
    /* 8c077f74  mov.l @(0x8c07808c),r2 */
    r2 = 0x8c110e00u;
    /* 8c077f76  fmov fr5,fr3 */
    /* 8c077f78  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc(fr5);
    /* 8c077f7a  fmov.s fr7,@r3 */
    wrf32(r3, fr7);
    /* 8c077f7c  mov.l @(0x8c078098),r0 */
    /* 8c077f7e  fmov.s fr7,@r2 */
    wrf32(r2, fr7);
    /* 8c077f80  sts fpul,r7 */
    r7 = fpul;
    /* 8c077f82  fmov.s fr6,@r1 */
    wrf32(r1, fr6);
    /* 8c077f84  mov.l @(0x8c078094),r3 */
    r3 = 0x8c110e08u;
    /* 8c077f86  fmov.s fr5,@r3 */
    wrf32(r3, fr5);
    /* 8c077f88  fmov.s @r1,fr3 */
    /* 8c077f8a  mov.l @(0x8c07808c),r1 */
    /* 8c077f8c  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc(rdf32(0x8c110e04u));
    /* 8c077f8e  mov.l @r0,r2 */
    r2 = rd32(0x8c110df8u);
    /* 8c077f90  fmov.s @r1,fr3 */
    fr3 = rdf32(0x8c110e00u);
    /* 8c077f92  mov.l @(0x8c078088),r1 */
    /* 8c077f94  sts fpul,r6 */
    r6 = fpul;
    /* 8c077f96  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc(fr3);
    /* 8c077f98  fmov.s @r1,fr3 */
    fr3 = rdf32(0x8c110dfcu);
    /* 8c077f9a  sts fpul,r5 */
    r5 = fpul;
    /* 8c077f9c  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc(fr3);
    /* 8c077f9e  jsr @r2; 8c077fa0  sts fpul,r4 */
    r4 = fpul;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    r0 = tc_call(r2, &a);
    /* 8c077fa2  mov.l @(0x8c0780a0),r3 */
    /* 8c077fa4  mov.l @(0x8c07809c),r4 */
    /* 8c077fa6  jsr @r3; 8c077fa8  nop */
    a.r[0] = 0x8c0fc51cu;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    r0 = tc_call(0x8c0553fcu, &a);
    r13 = sh4_r(13);
    /* 8c077faa  mov #8,r0 */
    /* 8c077fac  fldi1 fr3 */
    fr3 = 1.0f;
    /* 8c077fae  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x8u);
    /* 8c077fb0  mov #24,r0 */
    r0 = 0x18u;
    /* 8c077fb2  fneg fr3 */
    /* 8c077fb4  mov r13,r4 */
    /* 8c077fb6  fadd fr3,fr2 */
    fr2 = fr2 + (-fr3);
    /* 8c077fb8  fldi1 fr1 */
    fr1 = 1.0f;
    /* 8c077fba  mov.l @(0x8c0780a4),r12 */
    r12 = 0x8c054adcu;
    /* 8c077fbc  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c077fbe  mov #20,r0 */
    /* 8c077fc0  fmov.s @(r0,r15),fr0 */
    fr0 = rdf32(r15 + 0x14u);
    /* 8c077fc2  mov #32,r0 */
    r0 = 0x20u;
    /* 8c077fc4  fmov.s @r15,fr6 */
    fr6 = rdf32(r15);
    /* 8c077fc6  fadd fr1,fr0 */
    fr0 = fr0 + fr1;
    /* 8c077fc8  fmov fr2,fr5 */
    fr5 = fr2;
    /* 8c077fca  fmov fr2,fr7 */
    fr7 = fr2;
    /* 8c077fcc  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c077fce  jsr @r12; 8c077fd0  fmov fr0,fr4 */
    fr4 = fr0;
    sh4_set_r(12, r12);
    a.r[0] = r13;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    r0 = tc_call(0x8c054adcu, &a);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c077fd2  fldi1 fr3 */
    /* 8c077fd4  mov #24,r0 */
    /* 8c077fd6  fmov.s @r15,fr2 */
    /* 8c077fd8  mov r13,r4 */
    /* 8c077fda  fneg fr3 */
    /* 8c077fdc  fadd fr3,fr2 */
    fr2 = rdf32(r15) + (-(1.0f));
    /* 8c077fde  fmov.s @(r0,r15),fr7 */
    fr7 = rdf32(r15 + 0x18u);
    /* 8c077fe0  mov #16,r0 */
    r0 = 0x10u;
    /* 8c077fe2  fldi1 fr1 */
    fr1 = 1.0f;
    /* 8c077fe4  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c077fe6  mov #4,r0 */
    /* 8c077fe8  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x4u);
    /* 8c077fea  fmov fr2,fr6 */
    fr6 = fr2;
    /* 8c077fec  fadd fr1,fr5 */
    fr5 = fr5 + fr1;
    /* 8c077fee  jsr @r12; 8c077ff0  fmov fr2,fr4 */
    fr4 = fr2;
    a.r[0] = r13;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    r0 = tc_call(r12, &a);
    r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
    /* 8c077ff2  mov #8,r0 */
    /* 8c077ff4  fldi1 fr3 */
    fr3 = 1.0f;
    /* 8c077ff6  fmov.s @(r0,r15),fr7 */
    fr7 = rdf32(r15 + 0x8u);
    /* 8c077ff8  mov #20,r0 */
    /* 8c077ffa  fmov.s @(r0,r15),fr6 */
    fr6 = rdf32(r15 + 0x14u);
    /* 8c077ffc  mova @(0x8c0780ac),r0 */
    /* 8c077ffe  fmov.s @r0,fr2 */
    fr2 = rdf32(0x8c0780acu);
    /* 8c078000  mov #8,r0 */
    /* 8c078002  fmov.s @(r0,r15),fr1 */
    fr1 = rdf32(r15 + 0x8u);
    /* 8c078004  extu.b r11,r13 */
    r13 = r11 & 0xffu;
    /* 8c078006  extu.b r10,r10 */
    r10 = r10 & 0xffu;
    /* 8c078008  mov.l @(0x8c0780a8),r3 */
    /* 8c07800a  fadd fr2,fr1 */
    fr1 = fr1 + fr2;
    /* 8c07800c  shll16 r13 */
    r13 <<= 16;
    /* 8c07800e  shll8 r10 */
    r10 <<= 8;
    /* 8c078010  fadd fr3,fr7 */
    fr7 = fr7 + fr3;
    /* 8c078012  extu.b r9,r9 */
    r9 = r9 & 0xffu;
    /* 8c078014  or r10,r13 */
    r13 |= r10;
    /* 8c078016  mov #12,r0 */
    r0 = 0xcu;
    /* 8c078018  fmov fr1,fr5 */
    fr5 = fr1;
    /* 8c07801a  or r9,r13 */
    r13 |= r9;
    /* 8c07801c  fmov.s fr1,@(r0,r15) */
    wrf32(r0 + r15, fr1);
    /* 8c07801e  or r3,r13 */
    r13 |= 0xff000000u;
    /* 8c078020  mov #20,r0 */
    r0 = 0x14u;
    /* 8c078022  mov r13,r4 */
    /* 8c078024  jsr @r12; 8c078026  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r0 + r15);
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(13, r13);
    a.r[0] = r13;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    r0 = tc_call(r12, &a);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c078028  mov #12,r0 */
    /* 8c07802a  mov r13,r4 */
    /* 8c07802c  fmov.s @(r0,r15),fr7 */
    fr7 = rdf32(r15 + 0xcu);
    /* 8c07802e  mov #16,r0 */
    /* 8c078030  fmov.s @(r0,r15),fr6 */
    fr6 = rdf32(r15 + 0x10u);
    /* 8c078032  mov #32,r0 */
    r0 = 0x20u;
    /* 8c078034  fmov fr7,fr5 */
    fr5 = fr7;
    /* 8c078036  jsr @r12; 8c078038  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r0 + r15);
    a.r[0] = r13;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    r0 = tc_call(r12, &a);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c07803a  mov #4,r0 */
    /* 8c07803c  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c07803e  fmov.s @(r0,r15),fr7 */
    fr7 = rdf32(r15 + 0x4u);
    /* 8c078040  mova @(0x8c0780ac),r0 */
    /* 8c078042  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c0780acu);
    /* 8c078044  mov #28,r0 */
    r0 = 0x1cu;
    /* 8c078046  mov r13,r4 */
    /* 8c078048  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c07804a  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c07804c  mov #12,r0 */
    /* 8c07804e  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0xcu);
    /* 8c078050  fmov fr2,fr6 */
    fr6 = fr2;
    /* 8c078052  jsr @r12; 8c078054  fmov fr2,fr4 */
    fr4 = fr2;
    a.r[0] = r13;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    r0 = tc_call(r12, &a);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c078056  fmov.s @r15,fr6 */
    /* 8c078058  mov #4,r0 */
    /* 8c07805a  fldi1 fr3 */
    /* 8c07805c  mov r13,r4 */
    /* 8c07805e  fadd fr3,fr6 */
    fr6 = rdf32(r15) + (1.0f);
    /* 8c078060  fmov.s @(r0,r15),fr7 */
    fr7 = rdf32(r15 + 0x4u);
    /* 8c078062  mov #16,r0 */
    r0 = 0x10u;
    /* 8c078064  fmov fr7,fr5 */
    fr5 = fr7;
    /* 8c078066  jsr @r12; 8c078068  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r0 + r15);
    a.r[0] = r13;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    r0 = tc_call(r12, &a);
    /* 8c07806a  add #36,r15 */
    r15 += 36u;
    /* 8c07806c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c07806e  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c078070  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c078072  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c078074  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c078076  rts; 8c078078  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
