#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c07ea08(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r7; (void)r12; (void)r13; (void)r15; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9;
    /* 8c07ea08  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c07ea0a  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c07ea0c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c07ea0e  add #-16,r15 */
    r15 -= 16u;
    /* 8c07ea10  mov r4,r12 */
    r12 = r4;
    /* 8c07ea12  mov r6,r4 */
    /* 8c07ea14  mov #12,r0 */
    r0 = 0xcu;
    /* 8c07ea16  mov r12,r13 */
    /* 8c07ea18  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, r5);
    /* 8c07ea1a  add #12,r13 */
    r13 = r12 + 12u;
    /* 8c07ea1c  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c07ea1e  mov #8,r0 */
    r0 = 0x8u;
    /* 8c07ea20  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c07ea22  mov r13,r5 */
    /* 8c07ea24  mov.l @(4,r15),r7 */
    r7 = rd32(r15 + 4u);
    /* 8c07ea26  add #8,r5 */
    r5 = r13 + 8u;
    /* 8c07ea28  fmov.s @r4+,fr9 */
    fr9 = rdf32(r6);
    r4 = r6 + 4u;
    /* 8c07ea2a  mov r7,r6 */
    /* 8c07ea2c  fmov.s @r6+,fr7 */
    fr7 = rdf32(r7);
    r6 = r7 + 4u;
    /* 8c07ea2e  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c07ea30  fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4u;
    /* 8c07ea32  fsub fr7,fr9 */
    fr9 = fr9 - fr7;
    /* 8c07ea34  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c07ea36  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c07ea38  fsub fr6,fr8 */
    fr8 = fr8 - fr6;
    /* 8c07ea3a  mov.l @(0x8c07ead4),r2 */
    /* 8c07ea3c  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c07ea3e  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c07ea40  fmov.s fr8,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr8);
    /* 8c07ea42  fmov.s fr9,@r13 */
    wrf32(r13, fr9);
    /* 8c07ea44  jsr @r2; 8c07ea46  mov r13,r4 */
    r4 = r13;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r13;
    r0 = tc_call(0x8c0612e4u, &a);
    fr0 = u2f(r0);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c07ea48  mova @(0x8c07ead8),r0 */
    /* 8c07ea4a  fmov fr0,fr4 */
    fr4 = fr0;
    /* 8c07ea4c  fmov.s @r0,fr3 */
    /* 8c07ea4e  fcmp/gt fr4,fr3 */
    /* 8c07ea50  bf 0x8c07ea64 */
    if (rdf32(0x8c07ead8u) > fr4) {
        /* 8c07ea52  mov r13,r4 */
        /* 8c07ea54  fldi0 fr5 */
        fr5 = 0.0f;
        /* 8c07ea56  add #8,r4 */
        r4 = r13 + 8u;
        /* 8c07ea58  fmov fr5,fr6 */
        fr6 = fr5;
        /* 8c07ea5a  fmov.s fr6,@r4 */
        wrf32(r4, fr6);
        /* 8c07ea5c  fmov.s fr6,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr6);
        /* 8c07ea5e  fldi1 fr7 */
        fr7 = 1.0f;
        /* 8c07ea60  bra 0x8c07ea86; 8c07ea62  fmov.s fr7,@r13 */
        wrf32(r13, fr7);
    } else {
        /* 8c07ea64  mov r13,r4 */
        /* 8c07ea66  fmov fr4,fr2 */
        /* 8c07ea68  fsrra fr2 */
        fr2 = sh4_fsrra(fr4);
        /* 8c07ea6a  mov r13,r5 */
        /* 8c07ea6c  add #8,r5 */
        r5 = r13 + 8u;
        /* 8c07ea6e  fmov.s fr2,@r15 */
        wrf32(r15, fr2);
        /* 8c07ea70  fmov.s @r4+,fr7 */
        fr7 = rdf32(r13);
        r4 = r13 + 4u;
        /* 8c07ea72  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c07ea74  fmul fr2,fr7 */
        fr7 = fr7 * fr2;
        /* 8c07ea76  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c07ea78  fmul fr2,fr6 */
        fr6 = fr6 * fr2;
        /* 8c07ea7a  fmul fr2,fr5 */
        fr5 = fr5 * fr2;
        /* 8c07ea7c  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c07ea7e  fmov.s fr6,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr6);
        /* 8c07ea80  fmov.s fr7,@r13 */
        wrf32(r13, fr7);
        /* 8c07ea82  fmov.s @r15,fr3 */
        /* 8c07ea84  fmul fr3,fr4 */
        fr4 = fr4 * rdf32(r15);
    }
    /* 8c07ea86  mov #8,r0 */
    /* 8c07ea88  fmov fr4,fr1 */
    fr1 = fr4;
    /* 8c07ea8a  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x8u);
    /* 8c07ea8c  mov #12,r0 */
    /* 8c07ea8e  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0xcu);
    /* 8c07ea90  mov r13,r6 */
    /* 8c07ea92  mov #24,r0 */
    r0 = 0x18u;
    /* 8c07ea94  mov r12,r5 */
    /* 8c07ea96  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c07ea98  add #8,r5 */
    r5 = r12 + 8u;
    /* 8c07ea9a  mov r12,r7 */
    r7 = r12;
    /* 8c07ea9c  fmov fr2,fr4 */
    /* 8c07ea9e  fsub fr1,fr4 */
    fr4 = fr2 - fr1;
    /* 8c07eaa0  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c07eaa2  fmov.s fr4,@(r0,r12) */
    wrf32(r0 + r12, fr4);
    /* 8c07eaa4  mov.l @(4,r15),r4 */
    r4 = rd32(r15 + 4u);
    /* 8c07eaa6  fmov.s @r6+,fr6 */
    fr6 = rdf32(r13);
    r6 = r13 + 4u;
    /* 8c07eaa8  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c07eaaa  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c07eaac  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c07eaae  fmac fr0,fr6,fr9 */
    fr9 = sh4_fmac(fr0, fr6, fr9);
    /* 8c07eab0  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c07eab2  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c07eab4  fmac fr0,fr7,fr8 */
    fr8 = sh4_fmac(fr0, fr7, fr8);
    /* 8c07eab6  fmac fr0,fr4,fr5 */
    fr5 = sh4_fmac(fr0, fr4, fr5);
    /* 8c07eab8  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c07eaba  fmov.s fr8,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr8);
    /* 8c07eabc  fmov.s fr9,@r7 */
    wrf32(r7, fr9);
    /* 8c07eabe  add #16,r15 */
    r15 += 16u;
    /* 8c07eac0  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c07eac2  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c07eac4  rts; 8c07eac6  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
