#include "tc_rt.h"

f32 fn_8c061378(u32 param_r4, u32 param_r5)
{
    f32 fv0[4];
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    fr0 = rdf32(param_r4);
    fr3 = 0.0f;
    fr1 = rdf32(param_r4 + 4);
    fr2 = rdf32(param_r4 + 8);
    fr4 = rdf32(param_r5);
    fr0 = fr0 - fr4;
    fr5 = rdf32(param_r5 + 4);
    fr1 = fr1 - fr5;
    fr6 = rdf32(param_r5 + 8);
    fr2 = fr2 - fr6;
    fv0[0] = fr0;
    fv0[1] = fr1;
    fv0[2] = fr2;
    fv0[3] = fr3;
    fr3 = sh4_fipr(fv0, fv0);
    return fr3;
}
