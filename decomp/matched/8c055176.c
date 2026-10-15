#include "tc_rt.h"

void fn_8c055176(u32 param_1, u32 param_r5)
{
    TcArgs args = {{0}, {0}};

    args.r[0] = param_1;
    args.r[1] = param_r5;
    tc_call(0x8c05514c, &args);
    wr8(param_1, (u8)(rd8(param_1) | 2));
}
