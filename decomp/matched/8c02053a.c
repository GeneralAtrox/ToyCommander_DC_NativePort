#include "tc_rt.h"

void fn_8c02053a(f32 param_1, s32 param_2)
{
    u32 entry;

    if (param_2 == 0) {
        return;
    }
    if (param_2 == -1) {
        param_2 = (s32)rd32(0x8c0a72bc);
    }
    entry = rd32(rd32(rd32(0x8c0c78a0) + 0x1c8) + (((u32)param_2 - 1u) << 2));
    if ((s32)rd32(rd32(entry + 0x100)) < 2) {
        return;
    }
    if (0.0f > param_1) {
        return;
    }
    entry = entry + 0x254;
    if (param_1 == 0.0f) {
        if ((rd32(entry + 4) & 0x40u) != 0) {
            wr32(entry + 4, rd32(entry + 4) & 0xffffffbfu);
        }
    } else {
        wr32(entry + 4, rd32(entry + 4) | 0x40u);
    }
    wrf32(entry + 0x24, param_1);
    wrf32(entry + 0x28, param_1);
}
