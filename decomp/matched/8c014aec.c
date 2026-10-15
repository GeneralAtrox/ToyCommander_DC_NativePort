#include "tc_rt.h"

u32 fn_8c014aec(u32 param_1)
{
    TcArgs args = { { param_1, 0, 0, 0 }, { 0 } };
    u32 r4;
    u32 r5;
    u32 r6;
    const u32 r7 = 0x00010000;
    s32 r3;
    int t;

    r6 = tc_call(0x8c014a10, &args);
    r4 = rd32(param_1 + 12);
    if (r6 == 0) {
        return r4;
    }
    r3 = (s32)rd32(param_1);
    r5 = rd32(param_1 + 16);
    if (r3 > 0) {
        t = (s32)r4 > (s32)r5;
        r4 = r4 + r6;
        if (t) {
            r5 = r5 + r7;
        }
        if ((s32)r4 >= (s32)r5) {
            goto zero;
        }
        goto store;
    }
    t = (s32)r4 >= (s32)r5;
    r4 = r4 + r6;
    if (!t) {
        r5 = r5 - r7;
    }
    if ((s32)r4 > (s32)r5) {
        goto store;
    }
zero:
    wr32(param_1, 0);
    r4 = r5;
store:
    r4 = r4 & 0xffff;
    wr32(param_1 + 12, r4);
    return r4;
}
