#include "tc_rt.h"

s32 fn_8c01c98e(u32 param_r4)
{
    /* sts.l PR,@-r15 at 0x8cffdffc is not modelled: PR is not visible through tc_rt.h. */
    TcArgs args = {0};
    u32 r0;

    /* bsr 0x8c01ca2c: r4 is still the parameter */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov r0,r4; jmp @r2 (0x8c0216e4): tail call with the result in r4 */
    args.r[0] = r0;
    return (s32)tc_call(0x8c0216e4, &args);
}
