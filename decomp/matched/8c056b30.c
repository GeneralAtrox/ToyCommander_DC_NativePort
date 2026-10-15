#include "tc_rt.h"

u32 fn_8c056b30(s32 param_1)
{
    if (param_1 == 0xf) {
        return 1;
    }
    if (param_1 == 0x18) {
        return 4;
    }
    if (param_1 == 0x20) {
        return 5;
    }
    return 0;
}
