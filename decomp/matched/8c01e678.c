#include "tc_rt.h"

u32 fn_8c01e678(u32 param_r4, u32 param_r5)
{
    TcArgs args;
    u32 r0;

    /* sts.l PR,@-r15 is not replicated: PR (the return address) is not
       available to this function, and lds.l @r15+,PR restores it anyway. */

    /* jsr @r3 -> 0x8c01ca2c, r4 = param_r4 */
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = 0;
    args.r[3] = 0;
    r0 = tc_call(0x8c01ca2c, &args);

    /* jsr @r2 -> 0x8c0210c8, r4 = r0 from previous call, r5 = param_r5 */
    args.r[0] = r0;
    args.r[1] = param_r5;
    args.r[2] = 0;
    args.r[3] = 0;
    (void)tc_call(0x8c0210c8, &args);

    /* rts; mov #0,r0 */
    return 0;
}
