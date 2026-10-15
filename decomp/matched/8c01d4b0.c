#include "tc_rt.h"

u32 fn_8c01d4b0(u32 param_r4)
{
    /* sts.l PR,@-r15 / lds.l @r15+,PR bracket the call and leave PR unchanged, so they are not modelled. */
    TcArgs args = {{0, 0, 0, 0}, {0}};

    args.r[0] = param_r4;
    (void)tc_call(0x8c01ca2c, &args);
    return 0;
}
