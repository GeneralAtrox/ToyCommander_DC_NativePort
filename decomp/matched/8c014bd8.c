#include "tc_rt.h"

void fn_8c014bd8(u32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    u32 r5 = (u32)param_2;

    if (param_3 == param_4) {
        r5 = 0u;
    } else if (param_3 > param_4) {
        r5 = 0u - r5;
    }
    wr32(param_1, 500u);
    wr32(param_1 + 4u, rd32(0x8c0a76c4u));
    wr32(param_1 + 8u, r5);
    wr32(param_1 + 12u, (u32)param_3);
    wr32(param_1 + 16u, (u32)param_4);
}
