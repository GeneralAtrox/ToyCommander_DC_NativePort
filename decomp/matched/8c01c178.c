#include "tc_rt.h"

s32 fn_8c01c178(u32 param_r4)
{
    TcArgs args = {0};
    f32 fr0;

    /* sts.l PR,@-r15 / lds.l @r15+,PR: PR is not reachable through tc_rt.h,
       and the pair leaves PR unchanged, so the save and restore are not modelled. */
    args.r[0] = param_r4;
    fr0 = tc_callf(0x8c01c0e8, &args);
    return sh4_ftrc(fr0);
}
