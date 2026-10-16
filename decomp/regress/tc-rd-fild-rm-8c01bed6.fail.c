/* BROKEN CONTROL: the result converts as unsigned, so a negative r0 becomes a large positive float. */
#include "tc_rt.h"

f32 fn_8c01bed6(u32 param_r4)
{
    TcArgs args = {0};
    u32 r0;

    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);
    return (f32)r0;
}
