#include "tc_rt.h"

u32 fn_8c01e460(u32 param_1)
{
    TcArgs args = {0};
    u32 uVar1;
    u32 uVar2;

    args.r[0] = param_1;
    uVar1 = tc_call(0x8c01ca2c, &args);
    args.r[0] = param_1;
    uVar2 = tc_call(0x8c01ca2c, &args);
    args.r[0] = uVar1;
    args.r[1] = uVar2;
    tc_call(0x8c020dd8, &args);
    return 0;
}
