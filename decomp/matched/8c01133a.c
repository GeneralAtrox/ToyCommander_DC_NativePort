#include "tc_rt.h"

void fn_8c01133a(u32 param_1, u32 param_2)
{
    f32 fr2;
    f32 fr3;
    u32 r0;
    u32 r3;

    fr3 = rdf32(param_2);
    r0 = 4;
    r3 = 0x8c0a3f04;
    wrf32(param_1, fr3);
    fr2 = rdf32(param_2 + r0);
    fr3 = rdf32(r3);
    fr2 = fr2 - fr3;
    wrf32(param_1 + r0, fr2);
}
