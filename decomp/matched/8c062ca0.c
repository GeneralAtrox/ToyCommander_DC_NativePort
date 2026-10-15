#include "tc_rt.h"

u32 fn_8c062ca0(u32 param_1, u32 param_2)
{
    f32 sin_v = 0.0f;
    f32 cos_v = 0.0f;

    sh4_fsca(param_2, &sin_v, &cos_v);
    wrf32(param_1 + 0x0, cos_v);
    wrf32(param_1 + 0x4, 0.0f);
    wrf32(param_1 + 0x8, sin_v);
    wrf32(param_1 + 0xc, 0.0f);
    wrf32(param_1 + 0x10, 1.0f);
    wrf32(param_1 + 0x14, 0.0f);
    wrf32(param_1 + 0x18, -sin_v);
    wrf32(param_1 + 0x1c, 0.0f);
    wrf32(param_1 + 0x20, cos_v);
    return param_1;
}
