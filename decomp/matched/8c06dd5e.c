#include "tc_rt.h"

u32 fn_8c06dd5e(s32 param_1)
{
    u32 r14 = (u32)param_1;
    u32 target;
    TcArgs args = {0};

    if (r14 == 0) {
        return 0;
    }
    if ((rd8(r14 + 7) & 0x80) == 0) {
        return 0;
    }
    if (rd32(r14 + 0x4c) == 0) {
        return 0;
    }
    target = rd32(r14 + 0x4c);
    args.r[0] = r14;
    return tc_call(target, &args);
}
