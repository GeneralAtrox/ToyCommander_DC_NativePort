#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c093d88(f32 param_fr4)
{
    u32 r0 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r15; (void)pr; (void)fr0; (void)fr3; (void)fr4;
    /* 8c093d88  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c093d8a  mov.l @(0x8c093d9c),r3 */
    /* 8c093d8c  jsr @r3; 8c093d8e  nop */
    a.fr[0] = fr4;
    r0 = tc_call(0x8c09a690u, &a);
    fr0 = u2f(r0);
    /* 8c093d90  mov.l @(0x8c093da0),r3 */
    /* 8c093d92  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c093d94  fmov fr0,fr3 */
    fr3 = fr0;
    /* 8c093d96  fmov.s @r3,fr0 */
    fr0 = rdf32(0x8c0a3820u);
    /* 8c093d98  rts; 8c093d9a  fmul fr3,fr0 */
    fr0 = fr0 * fr3;
    return fr0;
}
