#include "tc_rt.h"

u32 fn_8c073766(s32 param_1, u32 param_2)
{
    TcArgs a = {0};
    u32 r2;
    u32 r5;

    if (param_1 == -1) {
        return 0x8c111234u;
    }
    r2 = rd32(param_2 + 4u);
    if (param_1 >= (s32)r2) {
        return 0x8c111234u;
    }
    r5 = rd32(param_2);
    r5 = r5 + (u32)param_1 * 0x34u;
    a.r[0] = 0x8c0a89bcu;
    a.r[1] = r5;
    a.r[2] = 0u;
    a.r[3] = 0u;
    return tc_call(0x8c06e9b0u, &a);
}
