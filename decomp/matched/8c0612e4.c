#include "tc_rt.h"

f32 fn_8c0612e4(u32 param_r4)
{
    f32 v[4];

    v[0] = rdf32(param_r4);
    v[1] = rdf32(param_r4 + 4);
    v[2] = rdf32(param_r4 + 8);
    v[3] = 0.0f;
    return sh4_fipr(v, v);
}
