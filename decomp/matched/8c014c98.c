#include "tc_rt.h"

u32 fn_8c014c98(u32 param_1, u32 param_2)
{
    f32 sin_out;
    f32 cos_out;

    sh4_fsca(param_2, &sin_out, &cos_out);
    wrf32(param_1 + 4, sin_out);
    wrf32(param_1, cos_out);
    return param_1;
}
