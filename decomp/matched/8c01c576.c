#include "tc_rt.h"

s32 fn_8c01c576(u32 param_r4)
{
    TcArgs a = {0};
    u32 r0;

    /* sts.l PR,@-r15 (stack save of PR is not modelled: PR is not an input here) */

    /* bsr 0x8c01ca2c: r4 is passed through unchanged */
    a.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &a);

    /* mov r0,r4; jmp @r2 (0x8c01eba6): tail call with r4 = result */
    a.r[0] = r0;
    return (s32)tc_call(0x8c01eba6, &a);
}
