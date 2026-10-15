#include "tc_rt.h"

void fn_8c04977c(s32 param_1, s32 param_2)
{
    TcArgs args = {0};
    u32 base = (u32)param_1;
    u32 flags;
    u32 obj;
    u32 sub;
    u32 val;
    s32 count = param_2;

    if (rd32(0x8c0a72fc) != 0) {
        return;
    }
    flags = rd32(base + 0x64);
    if ((flags & 0x80) == 0) {
        return;
    }
    if ((flags & 1) == 0) {
        return;
    }
    obj = rd32(base + 0x10c);
    sub = rd32(obj + 0x140);
    if (rd32(obj + 0x158) != 0) {
        return;
    }
    if (count > 5000) {
        count = 5000;
    }
    val = rd32(sub + 0x214);
    args.r[0] = val;
    args.r[1] = 5;
    args.r[2] = 0x32;
    args.r[3] = (u32)count;
    tc_call(0x8c066cb8, &args);
}
