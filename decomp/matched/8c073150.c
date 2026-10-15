#include "tc_rt.h"

u32 fn_8c073150(u32 param_1)
{
    u32 r4 = param_1;

    if (r4 == 0) {
        return 0;
    }
    while ((r4 & 1) == 0) {
        r4 = r4 >> 1;
    }
    return r4;
}
