#include "tc_rt.h"

void fn_8c01c73e(u32 param_r4, u32 param_r5)
{
    TcArgs args1 = {0};
    TcArgs args2 = {0};
    u32 r0;

    /* bsr 0x8c01ca2c: r4 unchanged from entry */
    args1.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args1);

    /* jmp @r2 (0x8c020950): r4 = r0 from the call above, r5 unchanged from entry */
    args2.r[0] = r0;
    args2.r[1] = param_r5;
    (void)tc_call(0x8c020950, &args2);
}
