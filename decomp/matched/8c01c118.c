#include "tc_rt.h"

s32 fn_8c01c118(u32 param_1)
{
    u32 r5;
    u32 r3;
    s32 r0;

    r5 = rd32(param_1);
    r3 = r5;
    r0 = (s8)rd8(r5);
    r3 = r3 + 0x1;
    wr32(param_1, r3);
    return r0;
}
