#include "tc_rt.h"

void fn_8c014a74(s32 param_1, u32 param_2, u32 param_3)
{
    TcArgs a = {0};
    u32 base = (u32)param_1;
    u32 uVar1;

    a.r[0] = param_2;
    a.r[1] = rd32(base + 0xc);
    a.r[2] = param_3;
    uVar1 = tc_call(0x8c014984u, &a);

    a.r[0] = base;
    a.r[1] = uVar1;
    (void)tc_call(0x8c0149ecu, &a);

    wr32(base + 0x10, param_3 & 0xffffu);
}
