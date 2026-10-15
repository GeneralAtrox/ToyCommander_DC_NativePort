#include "tc_rt.h"

u32 fn_8c01e5ce(u32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdff4u;
    u32 uVar1;
    u32 uVar2;

    wr32(sp, param_1);
    args.r[0] = param_1;
    uVar1 = tc_call(0x8c01ca2c, &args);
    wr32(sp + 4, uVar1);
    args.r[0] = rd32(sp);
    uVar2 = tc_call(0x8c01ca2c, &args);
    args.r[0] = rd32(sp + 4);
    args.r[1] = uVar2;
    tc_call(0x8c023948, &args);
    return 0;
}
