#include "tc_rt.h"

s32 fn_8c06e994(u32 param_1, s32 param_2)
{
    u32 r6;
    u32 r2;

    r6 = rd32(param_1);
    if (r6 == 0) {
        return 0;
    }
    do {
        r2 = rd32(r6 + 4);
        if (r2 == (u32)param_2) {
            return (s32)r6;
        }
        r6 = rd32(r6);
    } while (r6 != 0);
    return 0;
}
