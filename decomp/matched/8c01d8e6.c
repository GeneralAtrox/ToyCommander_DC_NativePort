#include "tc_rt.h"

u32 fn_8c01d8e6(u32 param_r4)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 } };
    u32 r0;

    /* bsr 0x8c01ca2c: r4 is still the parameter */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    /* jsr @r2 (0x8c01f9cc): delay slot mov r0,r4 runs first */
    args.r[0] = r0;
    r0 = tc_call(0x8c01f9cc, &args);

    /* rts with delay slot mov #0,r0 */
    (void)r0;
    return 0;
}
