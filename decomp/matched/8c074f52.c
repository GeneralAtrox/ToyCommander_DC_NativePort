#include "tc_rt.h"

void fn_8c074f52(u32 param_r4, u32 param_r5, u32 param_r6)
{
    u32 r0 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r4; (void)r5; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c074f52  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c074f54  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c074f56  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c074f58  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c074f5a  add #-32,r15 */
    r15 -= 32u;
    /* 8c074f5c  mov.l @(0x8c0750b0),r11 */
    r11 = 0x8c0fc398u;
    /* 8c074f5e  mov r4,r12 */
    r12 = r4;
    /* 8c074f60  mov.l @(0x8c0750b4),r3 */
    /* 8c074f62  mov r15,r4 */
    r4 = r15;
    /* 8c074f64  mov.l @r11,r13 */
    /* 8c074f66  mov.l @r13,r13 */
    r13 = rd32(rd32(0x8c0fc398u));
    /* 8c074f68  jsr @r3; 8c074f6a  add #8,r4 */
    r4 += 8u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    r0 = tc_call(0x8c053fd8u, &a);
    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c074f6c  mov #1,r2 */
    /* 8c074f6e  tst r13,r2 */
    /* 8c074f70  bt 0x8c074f98 */
    if ((0x1u & r13) != 0) {
        /* 8c074f72  mov.l @r11,r6 */
        r6 = rd32(r11);
        /* 8c074f74  mov r12,r5 */
        /* 8c074f76  mov.l @(0x8c0750b8),r4 */
        /* 8c074f78  add #8,r5 */
        r5 = r12 + 8u;
        /* 8c074f7a  add #4,r6 */
        r6 += 4u;
        /* 8c074f7c  mov r12,r7 */
        r7 = r12;
        /* 8c074f7e  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c074f80  fmov.s @r4+,fr8 */
        fr8 = rdf32(0x8c0fc3c8u);
        r4 = 0x8c0fc3ccu;
        /* 8c074f82  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c074f84  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c074f86  fmul fr7,fr8 */
        fr8 = fr8 * fr7;
        /* 8c074f88  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c074f8a  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c074f8c  fmul fr6,fr9 */
        fr9 = fr9 * fr6;
        /* 8c074f8e  fmul fr4,fr5 */
        fr5 = fr5 * fr4;
        /* 8c074f90  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c074f92  fmov.s fr9,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr9);
        /* 8c074f94  bra 0x8c074fa6; 8c074f96  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
    } else {
        /* 8c074f98  mov r12,r4 */
        /* 8c074f9a  add #8,r4 */
        r4 = r12 + 8u;
        /* 8c074f9c  fldi0 fr4 */
        fr4 = 0.0f;
        /* 8c074f9e  mov r12,r5 */
        r5 = r12;
        /* 8c074fa0  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c074fa2  fmov.s fr4,@r4 */
        wrf32(r4, fr4);
        /* 8c074fa4  fmov.s fr4,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr4);
    }
    /* 8c074fa6  mov #2,r2 */
    /* 8c074fa8  tst r13,r2 */
    t = (0x2u & r13) == 0;
    /* 8c074faa  bt/s 0x8c074fe2; 8c074fac  mov #4,r2 */
    r2 = 0x4u;
    if (!t) {
        /* 8c074fae  mov.l @r11,r6 */
        r6 = rd32(r11);
        /* 8c074fb0  mov r15,r4 */
        /* 8c074fb2  mov r12,r5 */
        /* 8c074fb4  add #8,r4 */
        r4 = r15 + 8u;
        /* 8c074fb6  add #16,r6 */
        r6 += 16u;
        /* 8c074fb8  fmov.s @r4+,fr3 */
        fr3 = rdf32(r4);
        r4 += 4u;
        /* 8c074fba  fmov.s @r5+,fr8 */
        fr8 = rdf32(r12);
        r5 = r12 + 4u;
        /* 8c074fbc  mov #4,r0 */
        r0 = 0x4u;
        /* 8c074fbe  mov r12,r7 */
        r7 = r12;
        /* 8c074fc0  fmov.s @r5+,fr9 */
        fr9 = rdf32(r5);
        r5 += 4u;
        /* 8c074fc2  fmov.s @r5,fr10 */
        fr10 = rdf32(r5);
        /* 8c074fc4  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c074fc6  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c074fc8  fmov.s @r4+,fr11 */
        fr11 = rdf32(r4);
        r4 += 4u;
        /* 8c074fca  fmov.s @r6+,fr5 */
        fr5 = rdf32(r6);
        r6 += 4u;
        /* 8c074fcc  fmov fr7,fr0 */
        /* 8c074fce  fmac fr0,fr3,fr8 */
        fr8 = sh4_fmac(fr7, fr3, fr8);
        /* 8c074fd0  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c074fd2  fmov fr5,fr0 */
        /* 8c074fd4  fmac fr0,fr11,fr9 */
        fr9 = sh4_fmac(fr5, fr11, fr9);
        /* 8c074fd6  fmov.s @r4,fr6 */
        /* 8c074fd8  fmov fr4,fr0 */
        /* 8c074fda  fmac fr0,fr6,fr10 */
        fr10 = sh4_fmac(fr4, rdf32(r4), fr10);
        /* 8c074fdc  fmov.s fr10,@r5 */
        wrf32(r5, fr10);
        /* 8c074fde  fmov.s fr9,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr9);
        /* 8c074fe0  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
    }
    /* 8c074fe2  tst r2,r13 */
    /* 8c074fe4  bt 0x8c075018 */
    if ((r13 & r2) != 0) {
        /* 8c074fe6  mov.l @r11,r6 */
        r6 = rd32(r11);
        /* 8c074fe8  mov r15,r4 */
        /* 8c074fea  mov r12,r5 */
        /* 8c074fec  add #20,r4 */
        r4 = r15 + 20u;
        /* 8c074fee  add #28,r6 */
        r6 += 28u;
        /* 8c074ff0  fmov.s @r4+,fr11 */
        fr11 = rdf32(r4);
        r4 += 4u;
        /* 8c074ff2  fmov.s @r5+,fr10 */
        fr10 = rdf32(r12);
        r5 = r12 + 4u;
        /* 8c074ff4  mov r12,r7 */
        r7 = r12;
        /* 8c074ff6  fmov.s @r4+,fr3 */
        fr3 = rdf32(r4);
        r4 += 4u;
        /* 8c074ff8  fmov.s @r5+,fr8 */
        fr8 = rdf32(r5);
        r5 += 4u;
        /* 8c074ffa  fmov.s @r5,fr9 */
        fr9 = rdf32(r5);
        /* 8c074ffc  fmov.s fr3,@r15 */
        wrf32(r15, fr3);
        /* 8c074ffe  fmov.s @r6+,fr5 */
        fr5 = rdf32(r6);
        r6 += 4u;
        /* 8c075000  fmov.s @r4,fr7 */
        fr7 = rdf32(r4);
        /* 8c075002  fmov fr5,fr0 */
        /* 8c075004  fmac fr0,fr11,fr10 */
        fr10 = sh4_fmac(fr5, fr11, fr10);
        /* 8c075006  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c075008  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c07500a  fmov fr6,fr0 */
        /* 8c07500c  fmac fr0,fr3,fr8 */
        fr8 = sh4_fmac(fr6, fr3, fr8);
        /* 8c07500e  fmov fr4,fr0 */
        /* 8c075010  fmac fr0,fr7,fr9 */
        fr9 = sh4_fmac(fr4, fr7, fr9);
        /* 8c075012  fmov.s fr9,@r5 */
        wrf32(r5, fr9);
        /* 8c075014  fmov.s fr8,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr8);
        /* 8c075016  fmov.s fr10,@r7 */
        wrf32(r7, fr10);
    }
    /* 8c075018  add #32,r15 */
    r15 += 32u;
    /* 8c07501a  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c07501c  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c07501e  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c075020  rts; 8c075022  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
