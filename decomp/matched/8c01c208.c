#include "tc_rt.h"

void fn_8c01c208(u32 param_r4)
{
    TcArgs args = {0};

    /* sts.l PR,@-r15 and lds.l @r15+,PR are not modelled: PR is not visible
       to this runtime, and the pair leaves the stack word restored. */
    args.r[0] = param_r4;

    /* bsr 0x8c01ca2c (delay slot nop); r4 passes through unchanged. */
    (void)tc_call(0x8c01ca2cu, &args);
}
