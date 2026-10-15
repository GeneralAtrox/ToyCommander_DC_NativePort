#include "tc_rt.h"

s32 fn_8c014984(s32 param_1, u32 param_2, u32 param_3)
{
    u32 r4 = (u32)param_1;
    u32 r6 = param_3 & 0xffff;
    s32 r5 = (s32)(r6 - (param_2 & 0xffff));

    if (r5 == 0) {
        return 0;
    }
    if (r5 < 0) {
        r4 = 0u - r4;
        r5 = -r5;
    }
    if (r5 >= 32768) {
        r4 = 0u - r4;
    }
    return (s32)r4;
}
