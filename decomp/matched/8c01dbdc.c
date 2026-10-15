#include "tc_rt.h"

u32 fn_8c01dbdc(u32 param_1)
{
    TcArgs args = {0};
    u32 g = 0x8c0fc3c8u;

    args.r[0] = param_1;
    wrf32(g, tc_callf(0x8c01c0e8u, &args));
    wrf32(g + 4u, tc_callf(0x8c01c0e8u, &args));
    wrf32(g + 8u, tc_callf(0x8c01c0e8u, &args));
    return 0;
}
