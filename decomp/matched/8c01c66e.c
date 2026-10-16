#include "tc_rt.h"

s32 fn_8c01c66e(u32 param_1)
{
    TcArgs args = {0};
    u32 uVar1;
    u32 uVar2;

    wr32(0x8cffdff4, param_1);
    args.r[0] = param_1;
    uVar1 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff8, uVar1);
    args.r[0] = rd32(0x8cffdff4);
    uVar2 = tc_call(0x8c01ca2c, &args);
    args.r[0] = uVar1;
    args.r[1] = uVar2;
    return (s32)tc_call(0x8c01f904, &args);
}
