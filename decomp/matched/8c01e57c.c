#include "tc_rt.h"

u32 fn_8c01e57c(u32 param_1)
{
    TcArgs a = {{param_1, 0, 0, 0}, {0}, {0}, {0}};
    TcArgs b = {{0, 0, 0, 0}, {0}, {0}, {0}};
    u32 sp = 0x8cffe000u;
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;

    uVar1 = tc_call(0x8c01ca2c, &a);
    wr32(sp - 16, uVar1);
    uVar2 = tc_call(0x8c01ca2c, &a);
    wr32(sp - 12, uVar2);
    uVar3 = tc_call(0x8c01ca2c, &a);

    b.r[0] = uVar1;
    b.r[1] = uVar2;
    b.r[2] = uVar3;
    tc_call(0x8c023642, &b);
    return 0;
}
