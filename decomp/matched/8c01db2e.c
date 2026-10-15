#include "tc_rt.h"

u32 fn_8c01db2e(u32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u - 0x18u; /* r15 after the prologue: saved r13, PR, then 0x10 bytes of locals */
    u32 res1;
    u32 res2;
    u32 res3;
    u32 res4;
    u32 res5;

    args.r[0] = param_1;
    res1 = tc_call(0x8c01ca2cu, &args);
    wr32(sp, res1);
    res2 = tc_call(0x8c01ca2cu, &args);
    wr32(sp + 0x4u, res2);
    res3 = tc_call(0x8c01ca2cu, &args);
    wr32(sp + 0x8u, res3);
    res4 = tc_call(0x8c01ca2cu, &args);
    wr32(sp + 0xcu, res4);
    res5 = tc_call(0x8c01ca2cu, &args);
    wr32(sp - 0x4u, res5);

    args.r[0] = res1;
    args.r[1] = res2;
    args.r[2] = res3;
    args.r[3] = res4;
    args.s[0] = res5;
    (void)tc_call(0x8c020840u, &args);
    return 0;
}
