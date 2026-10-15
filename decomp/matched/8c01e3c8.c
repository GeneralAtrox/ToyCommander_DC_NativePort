#include "tc_rt.h"

u32 fn_8c01e3c8(u32 param_1)
{
    TcArgs args = {0};
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;
    u32 uVar4;
    u32 uVar5;

    args.r[0] = param_1;

    uVar1 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdfe8, uVar1);
    uVar2 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdfec, uVar2);
    uVar3 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff0, uVar3);
    uVar4 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff4, uVar4);
    uVar5 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdfe4, uVar5);

    args.r[0] = uVar1;
    args.r[1] = uVar2;
    args.r[2] = uVar3;
    args.r[3] = uVar4;
    args.s[0] = uVar5;
    (void)tc_call(0x8c0233f0, &args);

    return 0;
}
