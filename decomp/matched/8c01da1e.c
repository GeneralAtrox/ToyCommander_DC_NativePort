#include "tc_rt.h"

static u32 call_8c01ca2c(u32 arg)
{
    TcArgs args = {0};
    args.r[0] = arg;
    return tc_call(0x8c01ca2c, &args);
}

u32 fn_8c01da1e(u32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdff4; /* r15 after sts.l PR,@-r15 and add #-8,r15 */
    u32 ret1;
    u32 ret2;

    wr32(sp, param_1);
    ret1 = call_8c01ca2c(param_1);
    wr32(sp + 4, ret1);
    ret2 = call_8c01ca2c(rd32(sp));

    args.r[0] = rd32(sp + 4);
    args.r[1] = ret2;
    tc_call(0x8c01fd70, &args);

    return 0;
}
