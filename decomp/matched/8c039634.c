#include "tc_rt.h"

u32 fn_8c039634(u32 param_1, s32 param_2)
{
    if (param_1 == 0) {
        return 0;
    }
    if (param_2 < 1 || param_2 > 3) {
        return 0;
    }
    if (param_2 == 1) {
        if ((rd32(param_1) & 0x400) != 0) {
            return rd32(param_1 + 0x38);
        }
        return 0;
    }
    if (param_2 == 2) {
        if ((rd32(param_1) & 0x800) != 0) {
            return rd32(param_1 + 0x3c);
        }
        return 0;
    }
    if ((rd32(param_1) & 0x1000) != 0) {
        return rd32(param_1 + 0x40);
    }
    return 0;
}
