#include "tc_rt.h"

void fn_8c050b40(u32 param_1, s32 param_2)
{
    u32 r2;

    if (param_2 == 0) {
        return;
    }
    r2 = rd32((u32)param_2 + 0x38);
    if (r2 == 0) {
        return;
    }
    wr32(r2 + 0x934, param_1);
}
