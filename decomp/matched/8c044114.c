#include "tc_rt.h"

void fn_8c044114(u32 param_1)
{
    TcArgs args = {0};
    u32 v;
    u32 p4;
    u32 p;
    u32 x;

    v = rd32(param_1);
    if (v == 1) {
        args.r[0] = param_1;
        tc_call(0x8c043cb4u, &args);
        return;
    }
    if (v != 2) {
        return;
    }
    p4 = rd32(param_1 + 4u);
    p = rd32(p4 + 0x10cu);
    x = rd32(p + 0x54u);
    if (x == 1u || x == 2u || x == 3u) {
        args.r[0] = param_1;
        tc_call(0x8c043e32u, &args);
    }
}
