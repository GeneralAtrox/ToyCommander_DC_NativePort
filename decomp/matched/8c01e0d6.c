#include "tc_rt.h"

u32 fn_8c01e0d6(u32 param_r4)
{
    TcArgs args;
    u32 result;
    u32 i;

    /* sts.l PR,@-r15: stack save of PR is not modelled (no guest-visible state). */

    /* mov.l 0x8c01e374,r3 / jsr @r3 -> 0x8c01ca2c, r4 unchanged from entry. */
    args.r[0] = param_r4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
    }
    result = tc_call(0x8c01ca2c, &args);

    /* mov.l 0x8c01e388,r2 / jsr @r2 -> 0x8c021cac, r4 = r0 from the first call. */
    args.r[0] = result;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    (void)tc_call(0x8c021cac, &args);

    /* lds.l @r15+,PR; rts; mov #0,r0 */
    return 0;
}
