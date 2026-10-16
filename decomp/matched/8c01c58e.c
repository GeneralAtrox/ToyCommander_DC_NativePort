#include "tc_rt.h"

s32 fn_8c01c58e(u32 param_r4)
{
    TcArgs args = {0};
    u32 r0;

    /* sts.l PR,@-r15 and lds.l @r15+,PR are not modelled: tc_rt.h has no PR accessor. */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    args.r[0] = r0;
    return (s32)tc_call(0x8c01ebe6, &args);
}
