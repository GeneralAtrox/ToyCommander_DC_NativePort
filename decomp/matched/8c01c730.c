#include "tc_rt.h"

s32 fn_8c01c730(u32 param_r4)
{
    TcArgs args = {0};
    u32 r0;

    /* sts.l PR,@-r15 and the matching lds.l @r15+,PR in the jmp delay slot
       leave the stack and PR as they were; the caller's PR is not visible here. */

    /* bsr 0x8c01ca2c with r4 unchanged */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    /* jmp @r2 (0x8c020916) with r4 = r0 */
    args.r[0] = r0;
    return (s32)tc_call(0x8c020916, &args);
}
