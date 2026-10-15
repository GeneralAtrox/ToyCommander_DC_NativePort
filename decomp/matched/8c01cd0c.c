#include "tc_rt.h"

u32 fn_8c01cd0c(u32 param_1)
{
    TcArgs args = {0};

    /* mov.l r5,@r15 : r15 = 0x8cffe000 - 4 (sts.l PR) - 4 */
    wr32(0x8cffdff8, param_1);

    /* jsr @r3 with r4 = r5 = param_1 */
    args.r[0] = param_1;
    args.r[1] = param_1;
    args.s[0] = param_1;
    (void)tc_call(0x8c0430f0, &args);

    return 1;
}
