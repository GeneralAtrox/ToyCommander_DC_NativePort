#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

u32 fn_8c063896(u32 param_3, u32 param_4)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_3;
    r5 = (u32)param_4;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c063896  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c063898  mov r5,r13 */
    r13 = r5;
    /* 8c06389a  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c06389c  mov r5,r12 */
    r12 = r5;
    /* 8c06389e  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c0638a0  mov r4,r11 */
    r11 = r4;
    /* 8c0638a2  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0638a4  mov.l @(0x8c0639f4),r3 */
    /* 8c0638a6  jsr @r3; 8c0638a8  mov r5,r4 */
    r4 = r5;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r5;
    a.r[1] = r5;
    r0 = tc_call(0x8c0612e4u, &a);
    fr0 = u2f(r0);
    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c0638aa  mov #12,r0 */
    r0 = 0xcu;
    /* 8c0638ac  fmov fr0,fr3 */
    fr3 = fr0;
    /* 8c0638ae  fmov.s @(r0,r13),fr5 */
    fr5 = rdf32(r13 + 0xcu);
    /* 8c0638b0  mov r13,r4 */
    /* 8c0638b2  mov r11,r5 */
    /* 8c0638b4  add #8,r5 */
    r5 = r11 + 8u;
    /* 8c0638b6  fmov fr5,fr0 */
    /* 8c0638b8  fmac fr0,fr5,fr3 */
    fr3 = sh4_fmac(fr5, fr5, fr3);
    /* 8c0638ba  fmov.s @r4+,fr5 */
    fr5 = rdf32(r13);
    r4 = r13 + 4u;
    /* 8c0638bc  mov r11,r6 */
    r6 = r11;
    /* 8c0638be  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c0638c0  fmov fr3,fr4 */
    /* 8c0638c2  fsrra fr4 */
    fr4 = sh4_fsrra(fr3);
    /* 8c0638c4  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c0638c6  fmul fr0,fr6 */
    fr6 = fr6 * fr0;
    /* 8c0638c8  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c0638ca  fmul fr0,fr5 */
    fr5 = fr5 * fr0;
    /* 8c0638cc  fmov fr0,fr2 */
    fr2 = fr0;
    /* 8c0638ce  fmul fr0,fr4 */
    fr4 = fr4 * fr0;
    /* 8c0638d0  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c0638d2  fmov.s fr6,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr6);
    /* 8c0638d4  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c0638d6  fmov.s @(r0,r12),fr3 */
    /* 8c0638d8  fmul fr3,fr2 */
    fr2 = fr2 * rdf32(r12 + 0xcu);
    /* 8c0638da  fmov.s fr2,@(r0,r11) */
    wrf32(r0 + r11, fr2);
    /* 8c0638dc  mov r6,r0 */
    r0 = r11;
    /* 8c0638de  nop */
    /* 8c0638e0  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0638e2  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c0638e4  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0638e6  rts; 8c0638e8  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(5, r5); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
