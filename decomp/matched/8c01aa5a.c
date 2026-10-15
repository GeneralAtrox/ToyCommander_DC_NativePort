#include "tc_rt.h"

void fn_8c01aa5a(s32 param_r4, f32 param_fr4)
{
    u32 r0;
    f32 fr3;

    r0 = 0x00000120u;
    fr3 = rdf32((u32)param_r4 + r0);
    r0 = r0 + 0x14u;
    param_fr4 = param_fr4 * fr3;
    wrf32((u32)param_r4 + r0, param_fr4);
}
