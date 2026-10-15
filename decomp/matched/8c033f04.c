#include "tc_rt.h"

u32 fn_8c033f04(u32 param_1, u32 param_2)
{
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    fr8 = rdf32(param_2);
    fr6 = rdf32(param_1);
    fr9 = rdf32(param_2 + 4);
    fr7 = rdf32(param_1 + 4);
    fr6 = fr6 - fr8;
    fr4 = rdf32(param_2 + 8);
    fr5 = rdf32(param_1 + 8);
    fr7 = fr7 - fr9;
    fr5 = fr5 - fr4;
    wrf32(param_1 + 8, fr5);
    wrf32(param_1 + 4, fr7);
    wrf32(param_1, fr6);
    return param_1;
}
