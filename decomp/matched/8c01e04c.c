#include "tc_rt.h"

u32 fn_8c01e04c(u32 param_r4)
{
    TcArgs args = {{0}};
    u32 r0;

    /* sts.l PR,@-r15: the caller's PR is not exposed by the runtime, so 0 is stored. */
    wr32(0x8cffe000u - 4u, 0u);

    /* jsr @r3 (8c01ca2c): r4 is passed through unchanged. */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2cu, &args);

    /* jsr @r2 (8c022d2a): r4 = r0 from the first call. */
    args.r[0] = r0;
    (void)tc_call(0x8c022d2au, &args);

    /* lds.l @r15+,PR is a register-only restore; rts returns 0. */
    return 0;
}
