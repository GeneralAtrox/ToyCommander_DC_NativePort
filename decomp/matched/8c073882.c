#include "tc_rt.h"

void fn_8c073882(u32 param_r4)
{
    TcArgs args = {
        {0, 0, 0, 0},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0}
    };
    args.r[0] = param_r4;
    (void)tc_call(0x8c04f102u, &args);
}
