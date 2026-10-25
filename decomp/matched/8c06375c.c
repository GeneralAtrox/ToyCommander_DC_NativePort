#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c06375c(s32 param_r4)
{
    u32 r0 = 0, r2 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r15; (void)pr; (void)fr0; (void)fr3; (void)fr4;
    /* 8c06375c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c06375e  add #-4,r15 */
    r15 -= 4u;
    /* 8c063760  mov.l @(0x8c0639f4),r3 */
    /* 8c063762  jsr @r3; 8c063764  mov.l r4,@r15 */
    wr32(r15, (u32)param_r4);
    a.r[0] = (u32)param_r4;
    r0 = tc_call(0x8c0612e4u, &a);
    fr0 = u2f(r0);
    /* 8c063766  mov.l @r15,r2 */
    r2 = rd32(r15);
    /* 8c063768  mov #12,r0 */
    r0 = 0xcu;
    /* 8c06376a  fmov fr0,fr3 */
    fr3 = fr0;
    /* 8c06376c  fmov.s @(r0,r2),fr4 */
    fr4 = rdf32(r2 + 0xcu);
    /* 8c06376e  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c063770  fmac fr0,fr4,fr3 */
    fr3 = sh4_fmac(fr0, fr4, fr3);
    /* 8c063772  add #4,r15 */
    r15 += 4u;
    /* 8c063774  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c063776  rts; 8c063778  fmov fr3,fr0 */
    fr0 = fr3;
    return fr0;
}
