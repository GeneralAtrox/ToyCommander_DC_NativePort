#include "tc_rt.h"

f32 fn_8c01c0a0(u32 param_r4)
{
    TcArgs args = { { 0 }, { 0 }, { 0 }, { 0 } };
    u32 r0;

    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);
    args.r[0] = r0;
    return tc_callf(0x8c022218, &args);
}
