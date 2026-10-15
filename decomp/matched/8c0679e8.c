#include "tc_rt.h"

s32 fn_8c0679e8(s32 param_1)
{
    u32 base = 0x8c0ff0e4u + (u32)param_1 * 0x5cu;
    u32 r2 = (u32)rd16(base + 0x44u);
    u32 r1 = (u32)rd16(base + 0x3eu);
    return (s32)(r1 * r2);
}
