#include "tc_rt.h"

u32 fn_8c04ffe4(s32 param_1)
{
    if (param_1 == 1) {
        return 4;
    }
    if (param_1 == 100) {
        return 8;
    }
    if (param_1 == 200) {
        return 12;
    }
    if (param_1 == 202) {
        return 12;
    }
    if (param_1 == 203) {
        return 12;
    }
    return 4;
}
