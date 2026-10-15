#include "tc_rt.h"

u32 fn_8c01d8bc(u32 param_1)
{
    TcArgs a = {0};
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;

    /* r15 after the prologue (entry 0x8cffe000, minus 4, 4 and 8) */
    u32 sp = 0x8cffdff0u;

    a.r[0] = param_1;
    uVar1 = tc_call(0x8c01ca2c, &a);
    wr32(sp, uVar1);

    a.r[0] = param_1;
    uVar2 = tc_call(0x8c01ca2c, &a);
    wr32(sp + 4u, uVar2);

    a.r[0] = param_1;
    uVar3 = tc_call(0x8c01ca2c, &a);

    a.r[0] = uVar1;
    a.r[1] = uVar2;
    a.r[2] = uVar3;
    (void)tc_call(0x8c01f950, &a);

    return 0;
}
