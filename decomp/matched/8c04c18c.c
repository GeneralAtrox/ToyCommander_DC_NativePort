#include "tc_rt.h"

s32 fn_8c04c18c(s32 param_1, s32 param_2, u32 param_3)
{
    TcArgs args = {0};
    u32 product;
    u32 iVar1;

    product = (u32)param_1 * (u32)param_2;

    args.r[0] = product;
    args.r[1] = param_3;
    args.r[2] = param_3;
    iVar1 = tc_call(0x8c04c164u, &args);
    if (iVar1 != 0) {
        args.r[0] = iVar1;
        args.r[1] = product;
        tc_call(0x8c04eed8u, &args);
    }
    return (s32)iVar1;
}
