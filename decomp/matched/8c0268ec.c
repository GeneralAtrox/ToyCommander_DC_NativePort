#include "tc_rt.h"

s32 fn_8c0268ec(s32 param_1)
{
    u32 r3 = 0x8c0c78a0u;
    u32 r1 = 0x0000016cu;
    u32 r0 = rd32(r3);
    r0 = rd32(r0 + r1);
    return (s32)(r0 + (u32)param_1);
}
