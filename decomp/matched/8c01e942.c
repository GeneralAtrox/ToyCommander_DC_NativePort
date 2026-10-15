#include "tc_rt.h"

u32 fn_8c01e942(u32 param_r4)
{
    TcArgs args = {0};
    u32 r0;

    /* jsr 8c01ca2c with r4 = param_r4 */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    /* jsr 8c0219d4 with r4 = r0 from the first call; its return value is unused */
    args.r[0] = r0;
    (void)tc_call(0x8c0219d4, &args);

    /* the original returns 0 in r0 (mov #0,r0 in the rts delay slot) */
    return 0;
}
