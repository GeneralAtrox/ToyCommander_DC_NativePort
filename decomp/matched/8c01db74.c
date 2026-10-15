#include "tc_rt.h"

u32 fn_8c01db74(u32 param_1)
{
    TcArgs args = {0};
    u32 c1;
    u32 c2;
    u32 c3;
    u32 c4;
    u32 c5;
    u32 sp = 0x8cffe000u - 0x18u; /* r15 after the prologue (push r13, push PR, add #-0x10) */

    args.r[0] = param_1;
    c1 = tc_call(0x8c01ca2cu, &args);
    wr32(sp + 0x0u, c1);

    c2 = tc_call(0x8c01ca2cu, &args);
    wr32(sp + 0x4u, c2);

    c3 = tc_call(0x8c01ca2cu, &args);
    wr32(sp + 0x8u, c3);

    c4 = tc_call(0x8c01ca2cu, &args);
    wr32(sp + 0xcu, c4);

    c5 = tc_call(0x8c01ca2cu, &args);
    sp = sp - 0x4u;
    wr32(sp, c5);

    args.r[0] = c1;
    args.r[1] = c2;
    args.r[2] = c3;
    args.r[3] = c4;
    args.s[0] = c5;
    (void)tc_call(0x8c02088eu, &args);

    return 0;
}
