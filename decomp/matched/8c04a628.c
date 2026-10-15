#include "tc_rt.h"

u32 fn_8c04a628(s32 param_1)
{
    u32 r0;
    u8 r3;

    r0 = 0x8c0d9068u;
    r3 = rd8(r0 + (u32)param_1);
    r0 = (r3 == 0) ? 1u : 0u;
    r0 = r0 ^ 1u;
    return r0;
}
