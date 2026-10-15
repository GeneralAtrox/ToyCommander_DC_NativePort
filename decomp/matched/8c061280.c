#include "tc_rt.h"

f32 fn_8c061280(u32 param_r4, u32 param_r5)
{
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr15;
    f32 fv0[4];
    f32 fv12[4];

    fr2 = rdf32(param_r4);
    fr15 = 0.0f;
    sh4_set_fr(15, fr15);
    fr1 = rdf32(param_r4 + 4);
    fr0 = rdf32(param_r4 + 8);
    fr6 = rdf32(param_r5);
    fr5 = rdf32(param_r5 + 4);
    fr2 = fr2 - fr6;
    fr4 = rdf32(param_r5 + 8);
    fr1 = fr1 - fr5;
    fr3 = 0.0f;
    fr0 = fr0 - fr4;

    fv12[0] = sh4_fr(12);
    fv12[1] = sh4_fr(13);
    fv12[2] = sh4_fr(14);
    fv12[3] = fr15;
    fv0[0] = fr0;
    fv0[1] = fr1;
    fv0[2] = fr2;
    fv0[3] = fr3;

    return sh4_fipr(fv12, fv0);
}
