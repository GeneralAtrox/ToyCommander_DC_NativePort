#include "tc_rt.h"

u32 fn_8c01debe(u32 param_1)
{
    TcArgs args = { { 0 } };
    u32 uVar1;
    u32 uVar2;

    /* sts.l PR,@-r15 ; add #-0x8,r15 ; the PR save slot (0x8cffdffc) is not modelled */
    wr32(0x8cffdff4u, param_1);

    args.r[0] = param_1;
    uVar1 = tc_call(0x8c01ca2cu, &args);
    wr32(0x8cffdff8u, uVar1);

    args.r[0] = rd32(0x8cffdff4u);
    uVar2 = tc_call(0x8c01ca2cu, &args);

    args.r[0] = rd32(0x8cffdff8u);
    args.r[1] = uVar2;
    tc_call(0x8c0209f0u, &args);

    return 0;
}
