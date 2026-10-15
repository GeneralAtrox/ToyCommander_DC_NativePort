#include "tc_rt.h"

void fn_8c01430c(s32 param_r4, f32 param_fr4)
{
    u32 base = (u32)param_r4;
    f32 fr3 = rdf32(base + 0x124u);
    f32 fr4 = param_fr4 * fr3;
    wrf32(base + 0x140u, fr4);
}
