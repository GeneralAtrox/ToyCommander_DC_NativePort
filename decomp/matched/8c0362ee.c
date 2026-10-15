#include "tc_rt.h"

void fn_8c0362ee(s32 param_1)
{
    TcArgs args = {0};
    u32 base = (u32)param_1;
    u32 flags;
    u32 r5;
    u32 g;
    u32 r2;

    flags = rd32(base + 100);
    if ((flags & 0x8000u) == 0) {
        return;
    }
    r5 = rd32(base + 268);
    g = rd32(0x8c0a76c4u);
    r2 = rd32(r5 + 404);
    if (g < r2) {
        args.r[0] = base;
        args.r[1] = r5;
        tc_call(0x8c039dbcu, &args);
        return;
    }
    wr32(base + 100, flags & 0xffff7fffu);
    wr32(r5 + 400, 0);
    wr32(r5 + 404, 0);
    args.r[0] = base;
    args.r[1] = r5;
    args.r[2] = 0;
    tc_call(0x8c039d5eu, &args);
}
