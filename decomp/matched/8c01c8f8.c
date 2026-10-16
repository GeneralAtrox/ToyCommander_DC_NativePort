#include "tc_rt.h"

s32 fn_8c01c8f8(u32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 r0_a;
    u32 r0_b;

    /* sp is now 0x8cffdff4 (sts.l PR,@-r15 and add #-8,r15); the spilled PR is not modelled */
    wr32(0x8cffdff4u, param_1);
    args.r[0] = param_1;
    r0_a = tc_call(0x8c01ca2cu, &args);

    wr32(0x8cffdff8u, r0_a);
    args.r[0] = rd32(0x8cffdff4u);
    r0_b = tc_call(0x8c01ca2cu, &args);

    args.r[0] = rd32(0x8cffdff8u);
    args.r[1] = r0_b;
    return (s32)tc_call(0x8c02362cu, &args);
}
