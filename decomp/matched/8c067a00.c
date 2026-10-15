#include "tc_rt.h"

u32 fn_8c067a00(s32 param_1)
{
    u32 r0;
    u32 r3;

    r0 = 0x5cu;
    r3 = 0x8c0ff0e4u;
    r0 = (u32)param_1 * r0;
    r0 = r0 + r3;
    return r0;
}
