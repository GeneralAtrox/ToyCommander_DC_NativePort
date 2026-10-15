#include "tc_rt.h"

void fn_8c01c05a(u32 param_r4)
{
    TcArgs args = {0};
    u32 r0;

    /* bsr 0x8c01ca2c, r4 unchanged */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov r0,r4 ; jmp @r2 (0x8c01f462): tail call, result is discarded by this void function */
    args.r[0] = r0;
    (void)tc_callf(0x8c01f462, &args);
}
