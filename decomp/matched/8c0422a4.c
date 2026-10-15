#include "tc_rt.h"

u32 fn_8c0422a4(u32 param_1)
{
    u32 r3;

    r3 = rd32(0x8c0a7304u);
    if (r3 != 0) {
        wrf32(param_1, 0.0f);
    } else {
        wrf32(param_1, 1.0f);
    }
    return 1;
}
