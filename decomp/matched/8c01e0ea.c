#include "tc_rt.h"

u32 fn_8c01e0ea(u32 param_r4)
{
    TcArgs args = {0};
    u32 r0;

    /* The original's sts.l PR,@-r15 / lds.l @r15+,PR pair is not reproduced: PR is the
     * caller's return address, which this signature does not expose. */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);
    args.r[0] = r0;
    (void)tc_call(0x8c02304e, &args);
    return 0;
}
