#include "tc_rt.h"

s32 fn_8c01c7fa(u32 param_1)
{
    TcArgs args = {0};
    u32 r0_first;
    u32 r0_second;
    u32 r0_third;

    /* mov.l r13,@-r15: r15 is 0x8cffe000 at entry, so the saved r13 goes to 0x8cffdffc.
     * (sts.l PR,@-r15 would write the entry PR to 0x8cffdff8; there is no API to read PR, so it is not written.) */
    wr32(0x8cffdffc, sh4_r(13));

    args.r[0] = param_1;
    r0_first = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff0, r0_first);

    args.r[0] = param_1;
    r0_second = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff4, r0_second);

    args.r[0] = param_1;
    r0_third = tc_call(0x8c01ca2c, &args);

    /* Tail call: r4 = first result, r5 = second result, r6 = third result. */
    args.r[0] = r0_first;
    args.r[1] = r0_second;
    args.r[2] = r0_third;
    return (s32)tc_call(0x8c020b30, &args);
}
