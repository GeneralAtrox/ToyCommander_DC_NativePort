#include "tc_rt.h"

u32 fn_8c063b52(u32 param_1, u32 param_2, u32 param_3)
{
    f32 fr7;
    f32 fr9;
    f32 fr6;
    f32 fr8;
    f32 fr4;
    f32 fr5;
    f32 fr2;
    f32 fr3;

    fr7 = rdf32(param_3);
    fr9 = rdf32(param_2);
    fr6 = rdf32(param_3 + 4);
    fr8 = rdf32(param_2 + 4);
    fr9 = fr9 - fr7;
    fr4 = rdf32(param_3 + 8);
    fr5 = rdf32(param_2 + 8);
    fr8 = fr8 - fr6;
    fr5 = fr5 - fr4;
    wrf32(param_1 + 8, fr5);
    wrf32(param_1 + 4, fr8);
    wrf32(param_1, fr9);
    fr2 = rdf32(param_2 + 12);
    fr3 = rdf32(param_3 + 12);
    fr2 = fr2 - fr3;
    wrf32(param_1 + 12, fr2);
    return param_1;
}
