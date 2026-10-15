#include "tc_rt.h"

u32 fn_8c062cec(u32 param_1, u32 param_2)
{
    f32 sin_v;
    f32 cos_v;

    sh4_fsca(param_2, &sin_v, &cos_v);
    wrf32(param_1 + 0x0, cos_v);
    wrf32(param_1 + 0x4, -sin_v);
    wrf32(param_1 + 0x8, 0.0f);
    wrf32(param_1 + 0xc, sin_v);
    wrf32(param_1 + 0x10, cos_v);
    wrf32(param_1 + 0x14, 0.0f);
    wrf32(param_1 + 0x18, 0.0f);
    wrf32(param_1 + 0x1c, 0.0f);
    wrf32(param_1 + 0x20, 1.0f);
    return param_1;
}
