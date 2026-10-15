#include "tc_rt.h"

u32 fn_8c01e4a4(u32 param_1)
{
    /* r15 at entry is 0x8cffe000. sts.l PR,@-r15 and add #-0x8,r15 leave r15 = 0x8cffe000 - 12. */
    u32 sp = 0x8cffe000u - 12u;
    TcArgs args = {0};
    u32 ret1;
    u32 ret2;

    wr32(sp, param_1);

    args.r[0] = param_1;
    ret1 = tc_call(0x8c01ca2c, &args);
    wr32(sp + 4u, ret1);

    args.r[0] = param_1;
    ret2 = tc_call(0x8c01ca2c, &args);

    args.r[0] = ret1;
    args.r[1] = ret2;
    (void)tc_call(0x8c020f68, &args);

    return 0;
}
