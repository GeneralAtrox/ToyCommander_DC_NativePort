#include "tc_rt.h"

u32 fn_8c063e9e(u32 param_1, u32 param_2)
{
    f32 fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11, fr13;

    fr8 = 1.0f;
    fr8 = fr8 + fr8;
    fr9 = rdf32(param_2);
    fr7 = rdf32(param_2 + 4);
    fr4 = fr9;
    fr4 = fr4 * fr8;
    fr6 = rdf32(param_2 + 8);
    fr5 = fr7;
    fr5 = fr5 * fr8;
    fr3 = fr8;
    fr8 = fr6;
    fr8 = fr8 * fr3;
    fr13 = fr4;
    fr13 = fr13 * fr9;
    fr11 = fr4;
    fr11 = fr11 * fr7;
    fr9 = fr5;
    fr9 = fr9 * fr7;
    fr7 = fr5;
    fr7 = fr7 * fr6;
    fr1 = fr4;
    fr1 = fr1 * fr6;
    fr10 = fr8;
    fr10 = fr10 * fr6;
    fr6 = rdf32(param_2 + 12);
    fr3 = fr5;
    fr0 = fr6;
    fr0 = fr0 * fr4;
    fr4 = fr6;
    fr4 = fr4 * fr8;
    fr5 = fr6;
    fr5 = fr5 * fr3;
    fr3 = fr11;
    fr6 = 1.0f;
    fr3 = fr3 + fr4;
    fr2 = fr6;
    fr11 = fr11 - fr4;
    fr4 = fr6;
    fr4 = fr4 - fr13;
    fr2 = fr2 - fr9;
    fr2 = fr2 - fr10;
    wrf32(param_1, fr2);
    wrf32(param_1 + 4, fr3);
    fr3 = fr1;
    fr3 = fr3 - fr5;
    fr1 = fr1 + fr5;
    wrf32(param_1 + 8, fr3);
    fr3 = fr4;
    fr3 = fr3 - fr10;
    wrf32(param_1 + 12, fr11);
    wrf32(param_1 + 16, fr3);
    fr3 = fr7;
    fr3 = fr3 + fr0;
    wrf32(param_1 + 20, fr3);
    fr7 = fr7 - fr0;
    wrf32(param_1 + 24, fr1);
    fr4 = fr4 - fr9;
    wrf32(param_1 + 28, fr7);
    wrf32(param_1 + 32, fr4);
    return param_1;
}
