#include "tc_rt.h"

void fn_8c026588(u32 param_1, s32 param_2, s32 param_3)
{
    u32 r2;

    if (!(param_2 > 0)) {
        return;
    }
    do {
        r2 = rd32(param_1);
        param_2 = (s32)((u32)param_2 - 1u);
        r2 = r2 + (u32)param_3;
        wr32(param_1, r2);
        param_1 = param_1 + 4u;
        param_3 = (s32)((u32)param_3 - 4u);
    } while (param_2 > 0);
}
