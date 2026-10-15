#include "tc_rt.h"

u32 fn_8c01e826(u32 param_1)
{
    TcArgs args = {0};
    u32 result1;
    u32 result2;

    /* sts.l PR,@-r15 is not reproduced: the runtime API does not expose PR. */
    wr32(0x8cffdff4, param_1);

    args.r[0] = param_1;
    result1 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff8, result1);

    args.r[0] = rd32(0x8cffdff4);
    result2 = tc_call(0x8c01ca2c, &args);

    args.r[0] = rd32(0x8cffdff8);
    args.r[1] = result2;
    (void)tc_call(0x8c021790, &args);

    return 0;
}
