#include "tc_rt.h"

u32 fn_8c01fe84(s32 param_1)
{
    u32 p;
    u32 base;
    u32 e;
    u32 v;
    u32 w;

    if (param_1 == 0) {
        return 0;
    }
    p = (u32)param_1;
    if (param_1 == -1) {
        p = rd32(0x8c0a72bc);
    }
    base = rd32(rd32(0x8c0c78a0) + 0x1c8);
    e = rd32(base + ((p - 1) << 2));
    v = rd32(rd32(e + 0x100));
    if ((s32)v < 7) {
        return 0;
    }
    w = rd32(rd32(e + 0x108) + 0x114);
    if ((w & 2) == 0) {
        return 0;
    }
    return 1;
}
