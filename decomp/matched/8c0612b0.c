#include "tc_rt.h"

f32 fn_8c0612b0(u32 param_r4, f32 param_fr4)
{
    u32 r4 = param_r4;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 v[4];

    fr2 = rdf32(r4);
    r4 += 4;
    fr1 = rdf32(r4);
    r4 += 4;
    fr2 = fr2 * param_fr4;
    fr0 = rdf32(r4);
    fr1 = fr1 * param_fr4;
    fr3 = 0.0f;
    fr0 = fr0 * param_fr4;
    fr2 = fr2 - sh4_fr(14);
    fr1 = fr1 - sh4_fr(13);
    fr0 = fr0 - sh4_fr(12);
    v[0] = fr0;
    v[1] = fr1;
    v[2] = fr2;
    v[3] = fr3;
    fr3 = sh4_fipr(v, v);
    return fr3;
}
