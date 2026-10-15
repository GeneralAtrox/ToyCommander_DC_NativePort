#include "tc_rt.h"

u32 fn_8c052ac2(u32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u32 r4;
    u8 r1;

    wr32(0x8cffdff8, param_2);
    r4 = rd32(0x8c0fc384);
    if (rd32(r4 + 8) != 0xffffffffu) {
        args.r[0] = r4;
        args.r[1] = param_1;
        args.r[2] = rd32(0x8cffdff8);
        return tc_call(0x8c0749e8, &args);
    }
    r1 = rd8(param_1);
    wr32(rd32(0x8cffdff8), (u32)r1);
    return param_1 + 1;
}
