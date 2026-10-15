#include "tc_rt.h"

u32 fn_8c01e8a0(u32 param_r4)
{
    TcArgs a = {0};
    TcArgs b = {0};
    u32 r;

    /* sts.l PR,@-r15 is not reproduced: PR is not readable through tc_rt.h,
       and lds.l @r15+,PR restores it, so the only observable effect is the stack word. */
    a.r[0] = param_r4;
    r = tc_call(0x8c01ca2c, &a);

    b.r[0] = r;
    (void)tc_call(0x8c0224b2, &b);

    return 0;
}
