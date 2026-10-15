#include "tc_rt.h"

u32 fn_8c01e338(u32 param_1)
{
    TcArgs args = {0};
    u32 r0_1;
    u32 r0_2;
    u32 r0_3;
    u32 r0_4;

    args.r[0] = param_1;
    r0_1 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdfec, r0_1);

    args.r[0] = param_1;
    r0_2 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff0, r0_2);

    args.r[0] = param_1;
    r0_3 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff4, r0_3);

    args.r[0] = param_1;
    r0_4 = tc_call(0x8c01ca2c, &args);

    args.r[0] = r0_1;
    args.r[1] = r0_2;
    args.r[2] = r0_3;
    args.r[3] = r0_4;
    tc_call(0x8c023378, &args);
    return 0;
}
