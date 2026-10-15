#include "tc_rt.h"

s32 fn_8c05b6c2(s32 param_1)
{
    u32 r0;
    u32 r2;
    u32 r3;

    r0 = rd32((u32)param_1 + 0x34u);
    r3 = 0x34u;
    r2 = rd32(r0 + 0x18u);
    return (s32)(r2 * r3);
}
