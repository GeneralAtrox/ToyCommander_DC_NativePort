#include "tc_rt.h"

u32 fn_8c01e060(u32 param_r4)
{
    /* sts.l PR,@-r15 / lds.l @r15+,PR are not reproduced: PR is not visible here.
       The net effect on PR and r15 is nil. */
    TcArgs args = {0};
    u32 ret;

    args.r[0] = param_r4;
    ret = tc_call(0x8c01ca2c, &args);

    args.r[0] = ret;
    tc_call(0x8c022d5e, &args);
    return 0;
}
