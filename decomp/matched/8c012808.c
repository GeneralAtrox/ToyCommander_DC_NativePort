#include "tc_rt.h"

u32 fn_8c012808(f32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;
    u32 r7;

    fr9 = rdf32(param_3);
    r7 = param_2 + 8;
    fr7 = rdf32(param_4);
    fr10 = rdf32(param_3 + 4);
    fr8 = rdf32(param_4 + 4);
    fr6 = rdf32(param_3 + 8);
    fr5 = rdf32(param_4 + 8);
    fr10 = param_1 * fr8 + fr10;
    fr6 = param_1 * fr5 + fr6;
    fr9 = param_1 * fr7 + fr9;
    wrf32(r7, fr6);
    r7 = r7 - 4;
    wrf32(r7, fr10);
    wrf32(param_2, fr9);
    return param_2;
}
