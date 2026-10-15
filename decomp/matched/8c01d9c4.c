#include "tc_rt.h"

u32 fn_8c01d9c4(u32 param_1)
{
    TcArgs args = { { param_1 } };
    u32 first;
    u32 second;

    /* sts.l PR,@-r15 and the matching lds.l are not modelled: PR is not readable here. */
    /* add #-0x8,r15 puts the frame at 0x8cffdff4; mov.l r4,@r15 stores param_1 there. */
    wr32(0x8cffdff4u, param_1);
    first = tc_call(0x8c01ca2cu, &args);
    /* mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8u, first);
    /* bsr 0x8c01ca2c with r4 reloaded from @r15, which holds param_1 */
    second = tc_call(0x8c01ca2cu, &args);
    /* jsr @r3 with r4 = first (from @(4,r15)) and r5 = second */
    args.r[0] = first;
    args.r[1] = second;
    (void)tc_call(0x8c01fb38u, &args);
    return 0;
}
