#include "tc_rt.h"

u32 fn_8c01daea(u32 param_1)
{
    TcArgs a = {0};
    u32 sp = 0x8cffdff4u; /* r15 after sts.l PR,@-r15 and add #-0x8,r15 */
    u32 first;
    u32 second;

    wr32(sp, param_1);
    a.r[0] = param_1;
    first = tc_call(0x8c01ca2cu, &a);
    wr32(sp + 4u, first);

    a.r[0] = rd32(sp);
    second = tc_call(0x8c01ca2cu, &a);

    a.r[0] = rd32(sp + 4u);
    a.r[1] = second;
    (void)tc_call(0x8c0206b0u, &a);
    return 0;
}
