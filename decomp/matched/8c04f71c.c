#include "tc_rt.h"

u32 fn_8c04f71c(u32 param_1, s32 param_2, s32 param_3)
{
    u32 r4 = param_1;
    s32 r6 = param_3;
    u32 r2;

    if (r6 < 0 || r6 >= param_2) {
        return 0;
    }
    while (r6 > 0) {
        r2 = rd8(r4);
        r4 = r4 + 1;
        if (r2 < 0x20) {
            r6 = r6 - 1;
        }
    }
    if (r6 != 0) {
        return 0;
    }
    return r4;
}
