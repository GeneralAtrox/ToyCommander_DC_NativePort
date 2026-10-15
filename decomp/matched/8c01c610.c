#include "tc_rt.h"

void fn_8c01c610(u32 param_r4)
{
    TcArgs args = {0};
    u32 r0;

    /* bsr 0x8c01ca2c: r4 passes through unchanged */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    /* jmp @r2 (0x8c01f778): r4 = -1, r5 = r0 */
    args.r[0] = 0xffffffff;
    args.r[1] = r0;
    (void)tc_call(0x8c01f778, &args);
    return;
}
