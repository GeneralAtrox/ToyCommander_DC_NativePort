#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c0635f6(f32 param_fr4, u32 param_r4)
{
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr12 = 0.0f, fr13 = 0.0f, fr14 = 0.0f;
    fr4 = param_fr4;
    fr12 = sh4_fr(12);
    fr13 = sh4_fr(13);
    fr14 = sh4_fr(14);
    (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr12; (void)fr13; (void)fr14;
    /* 8c0635f6  fmov.s @r4+,fr3 */
    fr3 = rdf32(param_r4);
    param_r4 += 4u;
    /* 8c0635f8  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c0635fa  fmac fr0,fr3,fr14 */
    fr14 = sh4_fmac(fr0, fr3, fr14);
    /* 8c0635fc  fmov.s @r4+,fr3 */
    fr3 = rdf32(param_r4);
    param_r4 += 4u;
    /* 8c0635fe  fmac fr0,fr3,fr13 */
    fr13 = sh4_fmac(fr0, fr3, fr13);
    /* 8c063600  fmov.s @r4,fr2 */
    fr2 = rdf32(param_r4);
    /* 8c063602  rts; 8c063604  fmac fr0,fr2,fr12 */
    fr12 = sh4_fmac(fr0, fr2, fr12);
    sh4_set_fr(12, fr12); sh4_set_fr(13, fr13); sh4_set_fr(14, fr14);
    return fr0;
}
