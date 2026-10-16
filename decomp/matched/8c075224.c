#include "tc_rt.h"

void fn_8c075224(u32 param_1, u32 param_2)
{
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr2;

    fr3 = rdf32(param_2);
    fr4 = rdf32(0x8c075254u);
    fr5 = 1.0f;
    fr3 = fr3 + fr5;
    fr3 = fr3 * fr4;
    wrf32(param_1, fr3);
    fr2 = rdf32(param_2 + 4u);
    fr2 = fr2 + fr5;
    fr2 = fr2 * fr4;
    wrf32(param_1 + 4u, fr2);
}
