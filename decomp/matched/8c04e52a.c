#include "tc_rt.h"

u32 fn_8c04e52a(u32 param_r4)
{
    TcArgs args = {0};
    u32 idx;
    u32 base;

    if (rd32(0x8c0dfb4c) == 0) {
        return 0;
    }
    args.r[0] = param_r4;
    idx = tc_call(0x8c04e2b2, &args);
    if (idx == 0xffffffffu) {
        return 0;
    }
    base = rd32(0x8c0dfb40);
    return rd32(base + (idx << 3) + 4);
}
