#include "tc_rt.h"

u32 fn_8c0385c2(u32 param_1, u32 param_2, u32 param_3)
{
    f32 a0 = rdf32(param_2);
    f32 b0 = rdf32(param_3);
    f32 a1 = rdf32(param_2 + 4);
    f32 b1 = rdf32(param_3 + 4);
    f32 a2 = rdf32(param_2 + 8);
    f32 b2 = rdf32(param_3 + 8);
    f32 s0 = a0 + b0;
    f32 s1 = a1 + b1;
    f32 s2 = a2 + b2;

    wrf32(param_1 + 8, s2);
    wrf32(param_1 + 4, s1);
    wrf32(param_1, s0);
    return param_1;
}
