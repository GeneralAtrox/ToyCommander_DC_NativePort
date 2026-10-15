#include "tc_rt.h"

s32 fn_8c01c214(u32 param_1)
{
    TcArgs args = {0};
    u32 iVar1;
    u32 iVar2;

    args.r[0] = param_1;
    iVar1 = tc_call(0x8c01ca2c, &args);

    args.r[0] = param_1;
    iVar2 = tc_call(0x8c01ca2c, &args);

    return (s32)(iVar1 + iVar2);
}
