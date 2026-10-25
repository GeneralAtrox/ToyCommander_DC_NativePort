#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c06377a(s32 param_r4, s32 param_r5)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r15; (void)pr; (void)fr0; (void)fr2; (void)fr3;
    /* 8c06377a  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c06377c  add #-8,r15 */
    r15 -= 8u;
    /* 8c06377e  mov.l @(0x8c0639f8),r3 */
    /* 8c063780  mov.l r4,@r15 */
    wr32(r15, r4);
    /* 8c063782  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, (u32)param_r5);
    /* 8c063784  jsr @r3; 8c063786  mov.l @r15,r4 */
    r4 = rd32(r15);
    a.r[0] = r4;
    a.r[1] = (u32)param_r5;
    r0 = tc_call(0x8c0612ccu, &a);
    fr0 = u2f(r0);
    /* 8c063788  mov.l @(4,r15),r3 */
    r3 = rd32(r15 + 4u);
    /* 8c06378a  mov #12,r0 */
    r0 = 0xcu;
    /* 8c06378c  mov.l @r15,r2 */
    r2 = rd32(r15);
    /* 8c06378e  fmov fr0,fr3 */
    fr3 = fr0;
    /* 8c063790  fmov.s @(r0,r2),fr2 */
    fr2 = rdf32(r2 + 0xcu);
    /* 8c063792  fmov.s @(r0,r3),fr0 */
    fr0 = rdf32(r3 + 0xcu);
    /* 8c063794  fmac fr0,fr2,fr3 */
    fr3 = sh4_fmac(fr0, fr2, fr3);
    /* 8c063796  add #8,r15 */
    r15 += 8u;
    /* 8c063798  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c06379a  rts; 8c06379c  fmov fr3,fr0 */
    fr0 = fr3;
    return fr0;
}
