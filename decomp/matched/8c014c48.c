#include "tc_rt.h"

s32 fn_8c014c48(s32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 base = (u32)param_1;
    u32 r6;
    s32 r3;
    s32 r4;
    s32 r5;
    s32 clamp;

    args.r[0] = base;
    r6 = tc_call(0x8c014ba6u, &args);

    r4 = (s32)rd32(base + 0xc);
    if (r6 == 0) {
        return r4;
    }

    r4 = (s32)((u32)r4 + r6);
    r3 = (s32)rd32(base + 0x8);
    r5 = (s32)rd32(base + 0x10);
    if (r3 > 0) {
        clamp = (r4 >= r5);
    } else {
        clamp = (r4 <= r5);
    }
    if (clamp) {
        wr32(base + 0x8, 0);
        r4 = r5;
    }
    wr32(base + 0xc, (u32)r4);
    return r4;
}
