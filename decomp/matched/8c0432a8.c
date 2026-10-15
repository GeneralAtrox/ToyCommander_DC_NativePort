#include "tc_rt.h"

u32 fn_8c0432a8(u32 param_1)
{
    s32 v;

    v = (s32)rd32(param_1);
    if (v < 0) {
        return 1;
    }
    v = (s32)rd32(param_1 + 0x4);
    if (v < 0) {
        return 1;
    }
    v = (s32)rd32(param_1 + 0x8);
    if (v < 0) {
        return 1;
    }
    v = (s32)rd32(param_1 + 0xc);
    if (v <= 0) {
        return 1;
    }
    v = (s32)rd32(param_1 + 0x10);
    if (v <= 0) {
        return 1;
    }
    v = (s32)rd32(param_1 + 0x14);
    if (v <= 0) {
        return 1;
    }
    return 0;
}
