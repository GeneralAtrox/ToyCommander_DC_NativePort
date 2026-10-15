#include "tc_rt.h"

u32 fn_8c01f904(s32 param_1, s32 param_2)
{
    u32 r13;
    u32 r3;
    TcArgs args = {0};

    if (param_1 == 0) {
        return 0;
    }
    if (param_1 == -1) {
        param_1 = (s32)rd32(0x8c0a72bc);
    }
    r13 = ((u32)param_1 - 1) << 2;
    r13 = rd32(rd32(rd32(0x8c0c78a0) + 0x1c8) + r13);
    r3 = rd32(r13 + 0x100);
    r3 = rd32(r3);
    if ((s32)r3 < 5) {
        return 0;
    }
    if ((rd32(r13 + 0x64) & 2) != 0) {
        return 0;
    }
    if (param_2 == 0) {
        return 0;
    }
    args.r[0] = r13;
    args.r[1] = (u32)param_2;
    return tc_call(0x8c045e40, &args);
}
