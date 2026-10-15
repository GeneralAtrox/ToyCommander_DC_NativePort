#include "tc_rt.h"

u32 fn_8c074bc0(s32 param_1, u32 param_2, u32 param_3)
{
    u32 base = (u32)param_1;
    u32 r2;
    f32 zero = 0.0f;

    if (param_1 != 0) {
        r2 = rd32(base + 0x24);
        if (r2 != 0) {
            if (param_2 != 0) {
                wrf32(param_2, rdf32(base + 0x10));
            }
            if (param_3 != 0) {
                wrf32(param_3, rdf32(base + 0x14));
            }
            return 1;
        }
    }

    if (param_2 != 0) {
        wrf32(param_2, zero);
    }
    if (param_3 != 0) {
        wrf32(param_3, zero);
    }
    return 0;
}
