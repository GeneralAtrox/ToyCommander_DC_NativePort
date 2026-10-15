#include "tc_rt.h"

s32 fn_8c01c25c(u32 param_1)
{
    TcArgs args = {{0}};
    u32 sp;
    u32 first;
    u32 second;
    u32 product;

    /* r15 = 0x8cffe000 at entry; sts.l PR,@-r15 then add #-8,r15 gives 0x8cffdff4 */
    sp = 0x8cffe000u - 0xcu;

    wr32(sp, param_1);
    args.r[0] = param_1;
    first = tc_call(0x8c01ca2cu, &args);
    wr32(sp + 4u, first);

    args.r[0] = rd32(sp);
    second = tc_call(0x8c01ca2cu, &args);

    product = rd32(sp + 4u) * second;
    return (s32)product;
}
