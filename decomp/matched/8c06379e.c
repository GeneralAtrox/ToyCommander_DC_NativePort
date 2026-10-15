#include "tc_rt.h"

u32 fn_8c06379e(u32 param_1, u32 param_2, s32 param_3)
{
    f32 sin_v;
    f32 cos_v;
    f32 x;
    f32 y;
    f32 z;
    u32 angle;

    angle = (u32)(param_3 >> 1);
    sh4_fsca(angle, &sin_v, &cos_v);
    wrf32(param_1 + 12, cos_v);
    x = rdf32(param_2);
    y = rdf32(param_2 + 4);
    z = rdf32(param_2 + 8);
    wrf32(param_1 + 8, z * sin_v);
    wrf32(param_1 + 4, y * sin_v);
    wrf32(param_1, x * sin_v);
    return param_1;
}
