#include "tc_rt.h"

u32 fn_8c04ac3c(u32 param_1, u32 param_r5)
{
    TcArgs args = {{0}};
    u32 g;
    u32 r12;

    g = rd32(0x8c0a7348);
    r12 = g | param_1;
    wr32(0x8c0a7348, g + 256);

    args.r[0] = param_1;
    args.r[1] = param_r5;
    tc_call(0x8c04a700, &args);

    wr32(0x8c0da2b4 + (param_1 << 2), r12);
    return r12;
}
