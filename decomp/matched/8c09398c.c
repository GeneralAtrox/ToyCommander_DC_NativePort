#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c09398c(f32 param_fr4)
{
    u32 r4 = 0, r5 = 0, t = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    fr4 = param_fr4;
    (void)r4; (void)r5; (void)t; (void)fr0; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c09398c  fmov fr4,fr6 */
    /* 8c09398e  fmul fr4,fr6 */
    fr6 = fr4 * fr4;
    /* 8c093990  mov.l @(0x8c0939ac),r5 */
    /* 8c093992  mov #6,r4 */
    r4 = 0x6u;
    /* 8c093994  fmov.s @r5+,fr5 */
    fr5 = rdf32(0x8c0a37ecu);
    r5 = 0x8c0a37f0u;
    do {
        /* 8c093996  fmov.s @r5+,fr3 */
        fr3 = rdf32(r5);
        r5 += 4u;
        /* 8c093998  add #-1,r4 */
        r4 -= 1u;
        /* 8c09399a  fmov fr6,fr0 */
        fr0 = fr6;
        /* 8c09399c  cmp/pl r4 */
        t = (s32)r4 > 0;
        /* 8c09399e  fmac fr0,fr5,fr3 */
        fr3 = sh4_fmac(fr0, fr5, fr3);
        /* 8c0939a0  bt/s 0x8c093996; 8c0939a2  fmov fr3,fr5 */
        fr5 = fr3;
    } while (t);
    /* 8c0939a4  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c0939a6  fmov fr5,fr6 */
    fr6 = fr5;
    /* 8c0939a8  rts; 8c0939aa  fmul fr6,fr0 */
    fr0 = fr0 * fr6;
    return fr0;
}
