#include "tc_rt.h"

s32 fn_8c010e1e(s32 param_1)
{
    u32 addr = (u32)param_1;
    u32 r3 = rd32(addr + 0x104u);

    if (r3 == 0u) {
        return 0;
    }
    return (s32)(rd32(r3 + 0x44u) + 8u);
}
