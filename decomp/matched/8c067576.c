#include "tc_rt.h"

u32 fn_8c067576(s32 param_1)
{
    u32 r0;
    u32 r1;

    r0 = 0x00000614u;
    r1 = 0x8c0fd894u;
    r0 = (u32)param_1 * r0;
    r0 = rd32(r1 + r0);
    return r0;
}
