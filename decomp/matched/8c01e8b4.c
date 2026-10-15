#include "tc_rt.h"

u32 fn_8c01e8b4(u32 param_r4)
{
    TcArgs a = {0};
    TcArgs b = {0};
    u32 r0;

    /* sts.l PR,@-r15 is not reproduced: PR (the caller's return address) is not available here. */

    /* jsr @r3 (0x8c01ca2c) with r4 = param_r4 */
    a.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &a);

    /* jsr @r2 (0x8c0224c4) with r4 = r0 from the first call (mov r0,r4 in the delay slot) */
    b.r[0] = r0;
    (void)tc_call(0x8c0224c4, &b);

    /* lds.l @r15+,PR is not reproduced; mov #0,r0 in the rts delay slot */
    return 0;
}
