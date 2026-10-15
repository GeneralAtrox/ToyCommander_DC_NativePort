#include "tc_rt.h"

void fn_8c03c954(s32 param_r4, f32 param_fr4)
{
    u32 base = (u32)param_r4;
    f32 fr3 = rdf32(base + 0x12c);
    f32 fr4 = param_fr4 * fr3;
    wrf32(base + 0x12c + 0x1c, fr4);
}
