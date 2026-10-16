#include "tc_rt.h"

s32 fn_8c01c918(u32 param_r4)
{
    TcArgs args = {{0}};
    TcArgs tail_args = {{0}};
    u32 r0;

    /* sts.l PR,@-r15 (saves the caller's PR; no runtime accessor for PR) */

    /* bsr 0x8c01ca2c: r4 is passed through unchanged */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    /* jmp @r2 to 0x8c024254 with r4 = r0; lds.l @r15+,PR is the delay slot */
    tail_args.r[0] = r0;
    return (s32)tc_call(0x8c024254, &tail_args);
}
