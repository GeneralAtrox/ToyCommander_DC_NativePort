#include "tc_rt.h"

/* Frame at entry r15 = 0x8cffe000:
 *   sts.l PR,@-r15  -> PR saved at 0x8cffdffc (not modelled: PR is not readable here)
 *   add #-8,r15     -> r15 = 0x8cffdff4
 *   @r15            = 0x8cffdff4 (param_1), @(4,r15) = 0x8cffdff8 (first result)
 */
u32 fn_8c01e5f0(u32 param_1)
{
    TcArgs args = {0};
    u32 first;
    u32 second;

    wr32(0x8cffdff4, param_1);

    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff8, first);

    args.r[0] = rd32(0x8cffdff4);
    second = tc_call(0x8c01ca2c, &args);

    args.r[0] = rd32(0x8cffdff8);
    args.r[1] = second;
    (void)tc_call(0x8c023b0c, &args);

    return 0;
}
