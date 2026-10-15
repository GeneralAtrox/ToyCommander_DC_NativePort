#include "tc_rt.h"

u32 fn_8c062d38(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 } };

    /* 0x8c0613cc takes no arguments; the delay slot still sets r4 = param_2. */
    args.r[0] = param_2;
    args.r[1] = param_2;
    args.r[2] = param_3;
    tc_call(0x8c0613cc, &args);

    /* 0x8c061bc8(param_1, param_3). */
    args.r[0] = param_1;
    args.r[1] = param_3;
    args.r[2] = param_3;
    tc_call(0x8c061bc8, &args);

    return param_1;
}
