#include "tc_rt.h"

u32 fn_8c0505de(u32 param_1, s32 param_2, s32 param_3)
{
    u32 i;
    u32 count;
    u32 base;

    i = 0;
    count = rd32(param_1);
    if (i >= count) {
        return 0xffffffffu;
    }
    do {
        base = rd32(param_1 + 8u);
        if (rd32(base + i * 20u + 4u) == (u32)param_2) {
            if (rd32(base + i * 20u) == (u32)param_3) {
                return i;
            }
        }
        i = i + 1u;
        count = rd32(param_1);
    } while (i < count);
    return 0xffffffffu;
}
