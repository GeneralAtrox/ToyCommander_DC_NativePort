#include "tc_rt.h"

u32 fn_8c0216e4(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 iv;
    u32 r3;
    u32 r5;
    u32 res;
    TcArgs args = {{0}};

    if (r4 == 0) {
        return 0;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = (r4 - 1u) << 2;
    iv = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + r4);

    r3 = rd32(rd32(iv + 256u));
    if (!((s32)r3 > 9)) {
        return 0;
    }

    r5 = rd32(iv + 268u);
    r3 = rd32(r5 + 324u);
    if (!((s32)r3 > 0)) {
        return 0;
    }

    if ((rd32(iv + 100u) & 2u) != 0) {
        return 0;
    }

    args.r[0] = iv;
    res = tc_call(0x8c03ffd8u, &args);
    if (res == 0) {
        return 0;
    }
    return rd32(res + 8u);
}
