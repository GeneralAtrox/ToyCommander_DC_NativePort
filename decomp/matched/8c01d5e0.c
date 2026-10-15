#include "tc_rt.h"

u32 fn_8c01d5e0(u32 param_1)
{
    TcArgs args;
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;

    args.r[0] = param_1;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    uVar1 = tc_call(0x8c01ca2c, &args);

    args.r[0] = param_1;
    uVar2 = tc_call(0x8c01ca2c, &args);

    uVar3 = rd32(0x8c0a72bc);
    args.r[0] = uVar3;
    args.r[1] = uVar1;
    args.r[2] = uVar2;
    args.r[3] = 0;
    (void)tc_call(0x8c0205ac, &args);

    return 0;
}
