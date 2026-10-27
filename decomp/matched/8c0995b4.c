#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c0995b4(f32 param_fr4)
{
    u32 r4 = 0, r5 = 0, t = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    fr4 = param_fr4;
    (void)r4; (void)r5; (void)t; (void)fr0; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c0995b4  fmov fr4,fr6 */
    /* 8c0995b6  fmul fr4,fr6 */
    fr6 = fr4 * fr4;
    /* 8c0995b8  mov.l @(0x8c0995d4),r5 */
    /* 8c0995ba  mov #5,r4 */
    r4 = 0x5u;
    /* 8c0995bc  fmov.s @r5+,fr5 */
    fr5 = rdf32(0x8c0a3a38u);
    r5 = 0x8c0a3a3cu;
    do {
        /* 8c0995be  fmov.s @r5+,fr3 */
        fr3 = rdf32(r5);
        r5 += 4u;
        /* 8c0995c0  add #-1,r4 */
        r4 -= 1u;
        /* 8c0995c2  fmov fr6,fr0 */
        fr0 = fr6;
        /* 8c0995c4  cmp/pl r4 */
        t = (s32)r4 > 0;
        /* 8c0995c6  fmac fr0,fr5,fr3 */
        fr3 = sh4_fmac(fr0, fr5, fr3);
        /* 8c0995c8  bt/s 0x8c0995be; 8c0995ca  fmov fr3,fr5 */
        fr5 = fr3;
    } while (t);
    /* 8c0995cc  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c0995ce  fmov fr5,fr6 */
    fr6 = fr5;
    /* 8c0995d0  rts; 8c0995d2  fmul fr6,fr0 */
    fr0 = fr0 * fr6;
    return fr0;
}
