#include "tc_rt.h"

u32 fn_8c014a10(u32 param_1)
{
    u32 g = 0x8c0a76c4;
    u32 r3 = rd32(param_1 + 8);
    u32 r5 = rd32(g) - r3;
    u32 r2 = rd32(param_1) | r5;
    u32 r1;
    TcArgs args = { { 0, 0, 0, 0 }, { 0 } };

    if (r2 == 0) {
        return 0;
    }
    r1 = rd32(param_1);
    r3 = rd32(param_1 + 4);
    r5 = r1 * r5;
    r3 = r3 + r5;
    wr32(param_1 + 4, r3);
    r2 = rd32(g);
    wr32(param_1 + 8, r2);
    args.r[0] = param_1;
    args.r[1] = r5;
    args.r[2] = g;
    return tc_call(0x8c0149b4, &args);
}
