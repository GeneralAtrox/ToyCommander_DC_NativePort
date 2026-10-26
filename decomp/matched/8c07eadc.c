#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

u32 fn_8c07eadc(u32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r15; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c07eadc  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c07eade  add #-16,r15 */
    r15 -= 16u;
    /* 8c07eae0  mov #8,r0 */
    r0 = 0x8u;
    /* 8c07eae2  mov.l @(0x8c07edf0),r3 */
    /* 8c07eae4  mov.l r4,@(12,r15) */
    wr32(r15 + 12u, r4);
    /* 8c07eae6  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c07eae8  mov #4,r0 */
    r0 = 0x4u;
    /* 8c07eaea  mov.l r5,@r15 */
    wr32(r15, r5);
    /* 8c07eaec  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c07eaee  mov.l @(12,r15),r5 */
    r5 = rd32(r15 + 12u);
    /* 8c07eaf0  jsr @r3; 8c07eaf2  mov.l @r15,r4 */
    r4 = rd32(r15);
    a.r[0] = r4;
    a.r[1] = r5;
    r0 = tc_call(0x8c061378u, &a);
    fr0 = u2f(r0);
    /* 8c07eaf4  mov #4,r0 */
    /* 8c07eaf6  fmov fr0,fr1 */
    fr1 = fr0;
    /* 8c07eaf8  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c07eafa  mov #8,r0 */
    /* 8c07eafc  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0x8u);
    /* 8c07eafe  mova @(0x8c07edf4),r0 */
    /* 8c07eb00  fmov.s @r0,fr2 */
    fr2 = rdf32(0x8c07edf4u);
    /* 8c07eb02  fadd fr3,fr4 */
    fr4 = fr4 + fr3;
    /* 8c07eb04  fmov fr4,fr0 */
    /* 8c07eb06  fmac fr0,fr4,fr2 */
    fr2 = sh4_fmac(fr4, fr4, fr2);
    /* 8c07eb08  fcmp/gt fr2,fr1 */
    /* 8c07eb0a  movt r0 */
    r0 = (fr1 > fr2);
    /* 8c07eb0c  add #16,r15 */
    r15 += 16u;
    /* 8c07eb0e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c07eb10  rts; 8c07eb12  xor #0x01,r0 */
    r0 ^= 0x01u;
    return r0;
}
