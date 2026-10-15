#include "tc_rt.h"

f32 fn_8c061394(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    f32 fv0[4];
    f32 fv4[4];
    f32 fr3;

    fv0[0] = rdf32(param_r4);
    fv0[3] = 0.0f;
    fv0[1] = rdf32(param_r4 + 4u);
    fv4[3] = 0.0f;
    fv0[2] = rdf32(param_r4 + 8u);
    fv4[0] = param_fr4;
    fv4[1] = param_fr5;
    fv4[2] = param_fr6;
    fr3 = sh4_fipr(fv4, fv0);
    return fr3;
}
