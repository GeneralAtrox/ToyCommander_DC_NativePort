#include "tc_rt.h"

void fn_8c050fa4(u32 param_r4, f32 param_fr4)
{
    f32 fr6;
    f32 fr7;
    f32 fr5;
    f32 fr4;

    fr6 = rdf32(param_r4);
    fr7 = param_fr4;
    fr5 = rdf32(param_r4 + 4);
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    fr4 = rdf32(param_r4 + 8);
    fr4 = fr4 * fr7;
    wrf32(param_r4 + 8, fr4);
    wrf32(param_r4 + 4, fr5);
    wrf32(param_r4, fr6);
}
