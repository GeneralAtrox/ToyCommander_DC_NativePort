#include "tc_rt.h"

s32 fn_8c02308a(s32 param_1, s32 param_2)
{
    u32 r0;

    r0 = (u32)param_1;
    r0 = r0 + 0xffffffffu;
    r0 = r0 << 2;
    r0 = r0 << 1;
    r0 = r0 + (u32)param_2;
    r0 = r0 + 0x1du;
    return (s32)r0;
}
