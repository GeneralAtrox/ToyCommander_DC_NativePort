#include "tc_rt.h"

u32 fn_8c04489e(u32 param_1)
{
    u32 g = rd32(0x8c0c78a0u);
    u32 h = rd32(g + 0xccu);
    s32 p0 = (s32)rd32(param_1);

    if (p0 >= (s32)rd32(h + 0x3cu)) {
        return 0;
    }
    s32 p1 = (s32)rd32(param_1 + 0x4u);
    if (p1 >= (s32)rd32(h + 0x40u)) {
        return 0;
    }
    s32 p2 = (s32)rd32(param_1 + 0x8u);
    if (p2 >= (s32)rd32(h + 0x44u)) {
        return 0;
    }
    if (p0 < 0) {
        return 0;
    }
    if (p1 < 0) {
        return 0;
    }
    if (p2 < 0) {
        return 0;
    }
    return 1;
}
