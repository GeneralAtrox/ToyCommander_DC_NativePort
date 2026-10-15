#include "tc_rt.h"

u32 fn_8c01e738(u32 param_r4)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 uVar1;

    args.r[0] = param_r4;
    uVar1 = tc_call(0x8c01ca2c, &args);
    args.r[0] = uVar1;
    (void)tc_call(0x8c0213d8, &args);
    return 0;
}
