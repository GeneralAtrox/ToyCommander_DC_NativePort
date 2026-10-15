#include "tc_rt.h"

u32 fn_8c01d55a(u32 param_1)
{
    TcArgs args = {0};
    u32 first;
    u32 second;

    /* sts.l PR,@-r15 is not reproduced: PR is not readable from C. */
    wr32(0x8cffdff4u, param_1);

    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff8u, first);

    args.r[0] = rd32(0x8cffdff4u);
    second = tc_call(0x8c01ca2c, &args);

    args.r[0] = rd32(0x8cffdff8u);
    args.r[1] = second;
    (void)tc_call(0x8c01ffc8, &args);

    return 0;
}
