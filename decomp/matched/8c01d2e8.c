#include "tc_rt.h"

u32 fn_8c01d2e8(u32 param_1)
{
    TcArgs args = {{0}};
    u32 ret1;
    u32 ret2;

    /* bsr 0x8c01ca2c, r4 = param_1 */
    args.r[0] = param_1;
    ret1 = tc_call(0x8c01ca2c, &args);

    /* bsr 0x8c01ca2c, r4 = param_1 (reloaded from the stack slot) */
    args.r[0] = param_1;
    ret2 = tc_call(0x8c01ca2c, &args);

    /* jsr @r3 with r3 = 0x8c020a4a, r4 = first result, r5 = second result */
    args.r[0] = ret1;
    args.r[1] = ret2;
    (void)tc_call(0x8c020a4a, &args);

    return 0;
}
