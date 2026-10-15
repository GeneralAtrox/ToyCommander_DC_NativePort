#include "tc_rt.h"

u32 fn_8c062c48(u32 param_1, u32 param_2)
{
    u32 sp = 0x8cffe000u - 8u;
    f32 sin_v;
    f32 cos_v;
    f32 fr3;
    f32 fr4;

    fr4 = 0.0f;
    fr3 = 1.0f;
    sh4_fsca(param_2, &sin_v, &cos_v);
    wrf32(sp, sin_v);
    wrf32(sp + 4u, cos_v);
    wrf32(param_1, fr3);
    wrf32(param_1 + 4u, fr4);
    wrf32(param_1 + 8u, fr4);
    wrf32(param_1 + 12u, fr4);
    fr3 = rdf32(sp + 4u);
    wrf32(param_1 + 16u, fr3);
    fr3 = rdf32(sp);
    fr3 = -fr3;
    wrf32(param_1 + 20u, fr3);
    wrf32(param_1 + 24u, fr4);
    fr3 = rdf32(sp);
    wrf32(param_1 + 28u, fr3);
    fr3 = rdf32(sp + 4u);
    wrf32(param_1 + 32u, fr3);
    return param_1;
}
