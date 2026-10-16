#include "tc_rt.h"

f32 fn_8c014e18(s32 param_r4)
{
    u32 addr = (u32)param_r4;

    if (addr == 0) {
        return 0.0f;
    }
    return rdf32(addr + 0x2c);
}
