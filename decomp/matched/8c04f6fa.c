#include "tc_rt.h"

void fn_8c04f6fa(u32 param_1, u32 param_2)
{
    f32 fr3;
    f32 fr4;

    fr3 = rdf32(param_2);
    fr4 = rdf32(param_1);
    wrf32(param_1, fr3);
    wrf32(param_2, fr4);
}
