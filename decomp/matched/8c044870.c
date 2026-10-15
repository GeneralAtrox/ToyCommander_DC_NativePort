#include "tc_rt.h"

u32 fn_8c044870(u32 param_1)
{
    if ((s32)rd32(param_1) < 0) {
        return 1;
    }
    if ((s32)rd32(param_1 + 0x4) < 0) {
        return 1;
    }
    if ((s32)rd32(param_1 + 0x8) < 0) {
        return 1;
    }
    if ((s32)rd32(param_1 + 0xc) <= 0) {
        return 1;
    }
    if ((s32)rd32(param_1 + 0x10) <= 0) {
        return 1;
    }
    if ((s32)rd32(param_1 + 0x14) <= 0) {
        return 1;
    }
    return 0;
}
