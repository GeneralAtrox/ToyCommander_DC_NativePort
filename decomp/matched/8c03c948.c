#include "tc_rt.h"

void fn_8c03c948(s32 param_r4, f32 param_fr4)
{
    u32 r0;
    f32 fr3;
    f32 fr4;

    r0 = 0x128;
    fr3 = rdf32((u32)param_r4 + r0);
    r0 = r0 + 0x1c;
    fr4 = param_fr4 * fr3;
    wrf32((u32)param_r4 + r0, fr4);
}
