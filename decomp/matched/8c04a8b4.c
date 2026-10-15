#include "tc_rt.h"

void fn_8c04a8b4(s32 param_1)
{
    if (param_1 < 0) {
        param_1 = 0;
    } else if (param_1 > 0x7f) {
        param_1 = 0x7f;
    }
    wr32(0x8c0da2a8u, (u32)param_1);
}
