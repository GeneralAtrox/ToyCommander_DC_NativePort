#include "tc_rt.h"

u32 fn_8c020950(s32 param_1, u32 param_r5)
{
    TcArgs args = {0};
    u32 r4;
    u32 entry;

    if (rd32(0x8c0a5ac4u) == 0) {
        args.r[0] = (u32)param_1;
        args.r[1] = param_r5;
        r4 = tc_call(0x8c03ffa8u, &args);
        r4 = rd32(r4 + 132u);
        if (r4 == 0) {
            return 0;
        }
        return rd32(r4 + 132u);
    }

    if (param_1 < 0) {
        return 0;
    }
    if (param_1 >= 4) {
        return 0;
    }
    entry = 0x8c0d5904u + (u32)param_1 * 620u;
    if ((rd32(entry) & 1u) == 0) {
        return 0;
    }
    r4 = rd32(entry + 132u);
    return rd32(r4 + 132u);
}
