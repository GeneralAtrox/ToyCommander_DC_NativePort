#include "tc_rt.h"

void fn_8c053e84(f32 param_1, s32 param_2)
{
    u32 base = (u32)param_2;
    f32 fr3;
    f32 fr2;

    fr3 = param_1;
    fr3 = fr3 * param_1;
    wrf32(base + 0x44, fr3);
    fr3 = rdf32(base + 0x40);
    fr2 = rdf32(base + 0x44);
    fr2 = fr2 - fr3;
    wrf32(base + 0x48, fr2);
}
