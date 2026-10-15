#include "tc_rt.h"

void fn_8c028f6a(u32 param_1, u32 param_r5)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 saved;

    saved = rd32(0x8c0fcfe0);
    wr32(0x8c0fcfe0, rd32(0x8c0c76e8));

    args.r[0] = param_1;
    args.r[1] = param_r5;
    args.r[2] = 5;
    (void)tc_call(0x8c05ba5a, &args);

    args.r[0] = param_1;
    args.r[1] = 0;
    (void)tc_call(0x8c05d42c, &args);

    wr32(0x8c0fcfe0, saved);
}
