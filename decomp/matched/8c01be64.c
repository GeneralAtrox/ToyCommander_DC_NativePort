#include "tc_rt.h"

u32 fn_8c01be64(s32 param_1)
{
    u32 r4 = (u32)param_1;

    r4 = r4 + 1u;
    r4 = r4 & 0xfffffffeu;
    return r4;
}
