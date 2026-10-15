#include "tc_rt.h"

void fn_8c011328(u32 param_1, u32 param_2)
{
    f32 fr2;
    f32 fr3;

    fr3 = rdf32(param_2);
    wrf32(param_1, fr3);
    fr2 = rdf32(param_2 + 4);
    fr3 = rdf32(0x8c0a3f00);
    fr2 = fr2 - fr3;
    wrf32(param_1 + 4, fr2);
}
