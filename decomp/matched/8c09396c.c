#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c09396c(f32 param_fr4)
{
    u32 r4 = 0, r5 = 0, t = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    fr4 = param_fr4;
    (void)r4; (void)r5; (void)t; (void)fr0; (void)fr3; (void)fr4; (void)fr5;
    /* 8c09396c  fmov fr4,fr5 */
    /* 8c09396e  fmul fr4,fr5 */
    fr5 = fr4 * fr4;
    /* 8c093970  mov.l @(0x8c093988),r5 */
    /* 8c093972  mov #6,r4 */
    r4 = 0x6u;
    /* 8c093974  fmov.s @r5+,fr4 */
    fr4 = rdf32(0x8c0a37d0u);
    r5 = 0x8c0a37d4u;
    do {
        /* 8c093976  fmov.s @r5+,fr3 */
        fr3 = rdf32(r5);
        r5 += 4u;
        /* 8c093978  add #-1,r4 */
        r4 -= 1u;
        /* 8c09397a  fmov fr5,fr0 */
        fr0 = fr5;
        /* 8c09397c  cmp/pl r4 */
        t = (s32)r4 > 0;
        /* 8c09397e  fmac fr0,fr4,fr3 */
        fr3 = sh4_fmac(fr0, fr4, fr3);
        /* 8c093980  bt/s 0x8c093976; 8c093982  fmov fr3,fr4 */
        fr4 = fr3;
    } while (t);
    /* 8c093984  rts; 8c093986  fmov fr4,fr0 */
    fr0 = fr4;
    return fr0;
}
