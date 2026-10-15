#include "tc_rt.h"

void fn_8c061bc8(u32 param_1, u32 param_2)
{
    f32 v[4];

    v[3] = 0.0f;
    v[2] = rdf32(param_2);
    v[1] = rdf32(param_2 + 4);
    v[0] = rdf32(param_2 + 8);
    sh4_ftrv(v);
    wrf32(param_1 + 8, v[0]);
    wrf32(param_1 + 4, v[1]);
    wrf32(param_1, v[2]);
}
