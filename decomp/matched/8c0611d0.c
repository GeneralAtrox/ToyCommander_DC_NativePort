#include "tc_rt.h"

f32 fn_8c0611d0(u32 param_r4)
{
    f32 sin_v = 0.0f;
    f32 cos_v = 0.0f;

    sh4_fsca(param_r4, &sin_v, &cos_v);
    return sin_v / cos_v;
}
