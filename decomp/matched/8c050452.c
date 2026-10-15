#include "tc_rt.h"

void fn_8c050452(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = { { 0 }, { 0 } };

    args.r[0] = param_1;
    args.r[1] = 0x14;
    args.r[2] = param_3;
    tc_call(0x8c04eed8, &args);
    wr32(param_1, param_2);
    wr32(param_1 + 4, param_3);
}
