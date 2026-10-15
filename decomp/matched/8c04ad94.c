#include "tc_rt.h"

s32 fn_8c04ad94(s32 param_1, u32 param_r4)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    s32 clamped;
    u32 handle;

    args.r[0] = param_r4;
    handle = tc_call(0x8c04acc0u, &args);
    if ((s32)handle == -1) {
        return -1;
    }

    clamped = param_1;
    if (clamped < 0) {
        clamped = 0;
    } else if (clamped > 0x7f) {
        clamped = 0x7f;
    }

    args.r[0] = handle;
    args.r[1] = (u32)clamped;
    tc_call(0x8c04a7a0u, &args);
    return clamped;
}
