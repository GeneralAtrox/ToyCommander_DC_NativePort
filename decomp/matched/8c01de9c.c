#include "tc_rt.h"

u32 fn_8c01de9c(u32 param_1)
{
    TcArgs args = { { param_1, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 first;
    u32 second;

    /* sts.l PR,@-r15 at 0x8cffdffc is skipped: PR is not available here. */
    /* add #-8,r15 -> r15 = 0x8cffdff4; mov.l r4,@r15 */
    wr32(0x8cffdff4, param_1);

    /* call 8c01ca2c with r4 = param_1 (r4 is unchanged in the delay slot) */
    first = tc_call(0x8c01ca2c, &args);
    /* mov.l r0,@(4,r15) */
    wr32(0x8cffdff8, first);

    /* call 8c01ca2c with r4 = mem[r15] */
    args.r[0] = rd32(0x8cffdff4);
    second = tc_call(0x8c01ca2c, &args);

    /* call 8c02099c with r4 = mem[r15+4], r5 = second result */
    args.r[0] = rd32(0x8cffdff8);
    args.r[1] = second;
    (void)tc_call(0x8c02099c, &args);

    return 0;
}
