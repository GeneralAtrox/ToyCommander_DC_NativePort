#include "tc_rt.h"

s32 fn_8c01c956(u32 param_r4)
{
    TcArgs args = {{0}};
    u32 uVar1;

    args.r[0] = param_r4;
    uVar1 = tc_call(0x8c01ca2c, &args);

    args.r[0] = uVar1;
    return (s32)tc_call(0x8c021264, &args);
}
