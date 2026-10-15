#include "tc_rt.h"

void fn_8c05d4ae(u32 param_1, u32 param_2)
{
    TcArgs args = {0};

    (void)tc_call(0x8c05b410, &args);

    wr32(0x8c0fcfe0, 0x8c0fcfec);

    args.r[0] = param_1;
    args.r[1] = param_2;
    args.r[2] = 7;
    (void)tc_call(0x8c05ba5a, &args);

    args = (TcArgs){0};
    (void)tc_call(0x8c05b41a, &args);

    args.r[0] = param_1;
    args.r[1] = 0;
    (void)tc_call(0x8c05d42c, &args);
}
