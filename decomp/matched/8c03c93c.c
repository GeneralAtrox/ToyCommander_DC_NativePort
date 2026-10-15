#include "tc_rt.h"

void fn_8c03c93c(s32 param_r4, f32 param_fr4)
{
    u32 base = (u32)param_r4;
    u32 r0 = 0x00000128u;
    f32 fr3 = rdf32(base + r0);
    r0 = r0 + 0x1c;
    f32 fr4 = param_fr4 * fr3;
    wrf32(base + r0, fr4);
}
