#include "tc_rt.h"

u32 fn_8c01d41a(u32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u;

    wr32(sp - 12u, param_1);
    args.r[0] = rd32(param_1);
    args.r[1] = 1u;
    wr32(param_1, tc_call(0x8c016344u, &args));
    return 0;
}
