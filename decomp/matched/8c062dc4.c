#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c062dc4(u32 param_r4)
{
    u32 r0 = 0, r15 = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    r15 = 0x8cffe000u;
    (void)r0; (void)r15; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c062dc4  add #-4,r15 */
    r15 -= 4u;
    /* 8c062dc6  mov #16,r0 */
    /* 8c062dc8  fmov.s @r4,fr3 */
    fr3 = rdf32(param_r4);
    /* 8c062dca  fmov.s fr3,@r15 */
    wrf32(r15, fr3);
    /* 8c062dcc  fmov.s @(r0,r4),fr5 */
    fr5 = rdf32(param_r4 + 0x10u);
    /* 8c062dce  mov #32,r0 */
    /* 8c062dd0  fmov.s @(r0,r4),fr9 */
    fr9 = rdf32(param_r4 + 0x20u);
    /* 8c062dd2  mov #12,r0 */
    /* 8c062dd4  fmov.s @(r0,r4),fr8 */
    fr8 = rdf32(param_r4 + 0xcu);
    /* 8c062dd6  mov #28,r0 */
    /* 8c062dd8  fmov.s @(r0,r4),fr11 */
    fr11 = rdf32(param_r4 + 0x1cu);
    /* 8c062dda  mov #8,r0 */
    /* 8c062ddc  fmov fr8,fr2 */
    fr2 = fr8;
    /* 8c062dde  fmul fr5,fr3 */
    fr3 = fr3 * fr5;
    /* 8c062de0  fmul fr11,fr2 */
    fr2 = fr2 * fr11;
    /* 8c062de2  fmov.s @(r0,r4),fr6 */
    fr6 = rdf32(param_r4 + 0x8u);
    /* 8c062de4  mov #24,r0 */
    /* 8c062de6  fmov fr9,fr0 */
    fr0 = fr9;
    /* 8c062de8  fmov.s @(r0,r4),fr4 */
    fr4 = rdf32(param_r4 + 0x18u);
    /* 8c062dea  mov #4,r0 */
    /* 8c062dec  fmov.s @(r0,r4),fr7 */
    fr7 = rdf32(param_r4 + 0x4u);
    /* 8c062dee  mov #20,r0 */
    r0 = 0x14u;
    /* 8c062df0  fmul fr6,fr2 */
    fr2 = fr2 * fr6;
    /* 8c062df2  fmov fr4,fr1 */
    /* 8c062df4  fmul fr7,fr1 */
    fr1 = fr4 * fr7;
    /* 8c062df6  fmov.s @(r0,r4),fr10 */
    fr10 = rdf32(param_r4 + 0x14u);
    /* 8c062df8  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, fr3, fr2);
    /* 8c062dfa  fmov fr4,fr3 */
    /* 8c062dfc  fmul fr5,fr3 */
    fr3 = fr4 * fr5;
    /* 8c062dfe  fmov fr10,fr0 */
    /* 8c062e00  fmac fr0,fr1,fr2 */
    fr2 = sh4_fmac(fr10, fr1, fr2);
    /* 8c062e02  fmul fr6,fr3 */
    /* 8c062e04  fsub fr3,fr2 */
    /* 8c062e06  fmov fr7,fr1 */
    /* 8c062e08  fmul fr8,fr1 */
    /* 8c062e0a  fmov fr10,fr3 */
    /* 8c062e0c  fmul fr11,fr3 */
    /* 8c062e0e  fmul fr9,fr1 */
    /* 8c062e10  fsub fr1,fr2 */
    /* 8c062e12  fmov.s @r15,fr1 */
    /* 8c062e14  fmul fr1,fr3 */
    /* 8c062e16  fmov fr2,fr0 */
    /* 8c062e18  fsub fr3,fr0 */
    fr0 = ((fr2 - (fr3 * fr6)) - ((fr7 * fr8) * fr9)) - ((fr10 * fr11) * rdf32(r15));
    /* 8c062e1a  rts; 8c062e1c  add #4,r15 */
    r15 += 4u;
    return fr0;
}
