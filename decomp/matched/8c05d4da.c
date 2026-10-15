#include "tc_rt.h"

s32 fn_8c05d4da(u32 param_1)
{
    TcArgs args = {{0}};
    u32 r0;
    u32 r8;

    args.r[0] = param_1;
    r0 = tc_call(0x8c05b6c2u, &args);
    r8 = r0;

    args.r[0] = param_1;
    r0 = tc_call(0x8c05b804u, &args);
    r0 = r0 + r8;
    r8 = r0;

    args.r[0] = param_1;
    r0 = tc_call(0x8c05cfb6u, &args);
    r0 = r0 + r8;

    return (s32)r0;
}
