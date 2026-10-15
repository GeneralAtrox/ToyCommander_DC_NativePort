#include "tc_rt.h"

s32 fn_8c0268a8(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r0;

    if (param_1 == -1) {
        r4 = rd32(0x8c0a72bc);
    }
    r4 = (r4 - 1) << 2;
    r0 = rd32(0x8c0c78a0);
    r0 = rd32(r0 + 456);
    r4 = rd32(r0 + r4);
    r0 = rd32(r4 + 272);
    return (s32)(r0 + (u32)param_2);
}
