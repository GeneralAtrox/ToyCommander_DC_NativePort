#include "tc_rt.h"

void fn_8c01ff58(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    u32 r5;
    u32 r7;

    if (param_2 == 0xffffffffu) {
        return;
    }

    wr32(param_1, rd32(param_1) | 0x2u);
    wr32(param_1 + 0x30u, param_2);
    wr32(param_1 + 0x34u, param_3);
    wr32(param_1 + 0x40u, param_6);

    if (param_4 == param_5) {
        return;
    }

    r7 = param_4 & 0xffffu;
    r5 = param_5 & 0xffffu;
    if ((s32)r7 > 0x8000) {
        r7 = r7 - 0x10000u;
    }

    wr32(param_1, rd32(param_1) | 0x10u);
    wr32(param_1 + 0x38u, r7);
    wr32(param_1 + 0x3cu, r5);
}
