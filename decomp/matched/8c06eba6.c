#include "tc_rt.h"

u32 fn_8c06eba6(s32 param_1, u32 param_r4)
{
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 r0;

    if (param_1 == 0) {
        return 0;
    }
    a.r[0] = param_r4;
    a.r[1] = (u32)param_1;
    r0 = tc_call(0x8c06e994u, &a);
    if (r0 == 0) {
        return 0;
    }
    return rd32(r0 + 8);
}
