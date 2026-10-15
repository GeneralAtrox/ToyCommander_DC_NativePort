#include "tc_rt.h"

s32 fn_8c073138(u32 param_1)
{
    u32 r4 = param_1;
    u32 r6 = 0u;

    if ((r4 & 1u) != 0u) {
        return 0;
    }
    do {
        r4 = r4 >> 1;
        r6 = r6 - 1u;
    } while ((r4 & 1u) == 0u);
    return (s32)r6;
}
