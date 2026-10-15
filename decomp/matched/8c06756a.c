#include "tc_rt.h"

u32 fn_8c06756a(s32 param_1)
{
    u32 r0;
    u32 r3;

    r0 = 0x00000614u;
    r3 = 0x8c0fd8a8u;
    r0 = (u32)param_1 * r0;
    r0 = r0 + r3;
    return r0;
}
