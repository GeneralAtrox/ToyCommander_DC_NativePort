#include "tc_rt.h"

u32 fn_8c0393dc(u32 param_1)
{
    u32 r0;

    if (param_1 == 0) {
        return 0;
    }
    r0 = rd32(param_1);
    if ((r0 & 1) == 0) {
        return 0;
    }
    r0 = rd32(param_1 + 4);
    return rd32(r0);
}
