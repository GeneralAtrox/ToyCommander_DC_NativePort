#include "tc_rt.h"

u32 fn_8c01d244(u32 param_1)
{
    TcArgs args = { { 0 } };
    u32 r1;
    u32 r12;

    args.r[0] = rd32(param_1);
    r1 = tc_call(0x8c01be76u, &args);
    wr32(param_1, r1 + 4u);
    r12 = r1;

    args.r[0] = param_1;
    if (tc_call(0x8c01ca2cu, &args) == 0u) {
        wr32(param_1, rd32(r12) + r12);
    }
    return 0u;
}
