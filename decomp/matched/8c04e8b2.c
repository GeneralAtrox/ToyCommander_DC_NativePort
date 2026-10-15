#include "tc_rt.h"

void fn_8c04e8b2(u32 param_1)
{
    TcArgs args = {0};
    u32 g;

    g = rd32(0x8c0e0078u);
    g = (g & 0xfffffffeu) | param_1;
    wr32(0x8c0e0078u, g);

    args.r[0] = param_1 ^ 1u;
    args.r[1] = 0x8c0e0078u;
    (void)tc_call(0x8c0babb4u, &args);
}
