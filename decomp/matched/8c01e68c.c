#include "tc_rt.h"

u32 fn_8c01e68c(u32 param_r4, u32 param_r5)
{
    TcArgs args = {{0}};
    u32 uVar1;

    /* sts.l PR,@-r15 is not modelled: PR is not visible to this code. */

    /* jsr @r3 -> 0x8c01ca2c, r4 = param_r4 */
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    uVar1 = tc_call(0x8c01ca2c, &args);

    /* jsr @r2 -> 0x8c02111c, r4 = result of first call, r5 = param_r5 */
    args.r[0] = uVar1;
    args.r[1] = param_r5;
    (void)tc_call(0x8c02111c, &args);

    /* lds.l @r15+,PR; rts; mov #0,r0 */
    return 0;
}
