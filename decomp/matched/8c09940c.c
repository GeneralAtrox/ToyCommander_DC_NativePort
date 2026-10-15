#include "tc_rt.h"

u32 fn_8c09940c(s32 param_1, u32 param_2)
{
    u32 old = rd32((u32)param_1 + 0x10u);
    wr32((u32)param_1 + 0x10u, param_2);
    return old;
}
