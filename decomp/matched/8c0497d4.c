#include "tc_rt.h"

void fn_8c0497d4(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 g;
    u32 v5;
    u32 p2;
    u32 r3;
    u32 r2;
    TcArgs args = {0};

    g = rd32(0x8c0a72fc);
    if (g != 0) {
        return;
    }
    v5 = rd32(p + 0x64);
    if ((v5 & 0x80) == 0) {
        return;
    }
    if ((v5 & 1) == 0) {
        return;
    }
    p2 = rd32(p + 0x10c);
    r3 = rd32(p2 + 0x140);
    r2 = rd32(p2 + 0x158);
    if (r2 != 0) {
        return;
    }
    args.r[0] = rd32(r3 + 0x214);
    args.r[1] = 1;
    args.r[2] = 0x28;
    args.r[3] = 150;
    args.s[0] = 6;
    (void)tc_call(0x8c066cb8, &args);
}
