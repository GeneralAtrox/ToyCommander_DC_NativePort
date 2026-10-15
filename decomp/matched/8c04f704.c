#include "tc_rt.h"

void fn_8c04f704(u32 param_1, u32 param_2, s32 param_3)
{
    s32 r7 = param_3;
    u8 r2;
    u8 r6;

    while (r7 > 0) {
        r2 = rd8(param_2);
        r7 = r7 - 1;
        r6 = rd8(param_1);
        wr8(param_1, r2);
        wr8(param_2, r6);
    }
}
