#include "tc_rt.h"

u32 fn_8c01e88c(u32 param_r4)
{
    TcArgs a;
    u32 r0;

    /* sts.l PR,@-r15: the caller's PR is not visible to this runtime, so the slot is not written. */

    /* jsr @r3 -> 0x8c01ca2c, r4 unchanged */
    a.r[0] = param_r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    r0 = tc_call(0x8c01ca2cu, &a);

    /* jsr @r2 -> 0x8c01fd3c, r4 = r0 */
    a.r[0] = r0;
    (void)tc_call(0x8c01fd3cu, &a);

    /* lds.l @r15+,PR; rts; mov #0,r0 (delay slot) */
    return 0;
}
