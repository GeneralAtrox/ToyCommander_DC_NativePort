#include "tc_rt.h"

u32 fn_8c01e7d2(u32 param_1)
{
    /* r15 = 0x8cffe000 at entry; the original pushes r13 and PR, then sub #0x10,
       so the frame base is 0x8cffe000 - 0x18. */
    u32 frame = 0x8cffdfe8u;
    TcArgs args = {0};
    TcArgs args2 = {0};
    u32 res;

    args.r[0] = param_1;

    res = tc_call(0x8c01ca2cu, &args);
    wr32(frame + 0x0u, res);

    res = tc_call(0x8c01ca2cu, &args);
    wr32(frame + 0x4u, res);

    res = tc_call(0x8c01ca2cu, &args);
    wr32(frame + 0xcu, res);

    res = tc_call(0x8c01ca2cu, &args);
    wr32(frame + 0x8u, res);

    res = tc_call(0x8c01ca2cu, &args);
    wr32(frame - 0x4u, res);

    args2.r[0] = rd32(frame);
    args2.r[1] = rd32(frame + 0x4u);
    args2.r[2] = rd32(frame + 0x8u);
    args2.r[3] = rd32(frame + 0xcu);
    args2.s[0] = rd32(frame - 0x4u);
    (void)tc_call(0x8c022116u, &args2);

    return 0;
}
