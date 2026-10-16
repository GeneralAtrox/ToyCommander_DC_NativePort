#include "tc_rt.h"

s32 fn_8c01c7da(u32 param_1)
{
    TcArgs args = {0};
    u32 ret1;
    u32 ret2;

    /* r15 = 0x8cffe000 at entry. sts.l PR,@-r15 and the PR restore are not modelled: PR is not visible here. */
    wr32(0x8cffdff4, param_1);

    args.r[0] = param_1;
    ret1 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff8, ret1);

    args.r[0] = rd32(0x8cffdff4);
    ret2 = tc_call(0x8c01ca2c, &args);

    args.r[0] = rd32(0x8cffdff8);
    args.r[1] = ret2;
    return (s32)tc_call(0x8c02308a, &args);
}
