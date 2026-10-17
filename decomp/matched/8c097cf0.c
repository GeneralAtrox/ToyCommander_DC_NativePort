#include "tc_rt.h"

void fn_8c097cf0(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 t = rd32(p + 0x54) + 2047u;
    s32 v = (s32)t;
    v = v >> 11;
    u32 r2 = ((u32)v) << 11;
    wr32(p + 0x58, r2);
    wr32(p + 0x5c, 0u);
}
