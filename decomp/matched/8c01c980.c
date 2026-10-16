#include "tc_rt.h"

s32 fn_8c01c980(u32 param_r4)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 r0;

    /* sts.l PR,@-r15 */

    /* bsr 0x8c01ca2c (r4 passed through unchanged) */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2cu, &args);

    /* mov r0,r4 ; jmp @r2 (0x8c02140c) ; lds.l @r15+,PR */
    args.r[0] = r0;
    return (s32)tc_call(0x8c02140cu, &args);
}
