#include "tc_rt.h"

u32 fn_8c0626fa(u32 param_1, u32 param_2, u32 param_3)
{
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    /* row 0: divide by param_3[0] */
    fr3 = rdf32(param_3);
    fr7 = 1.0f / fr3;
    fr5 = rdf32(param_2);
    fr6 = rdf32(param_2 + 4);
    fr5 = fr5 * fr7;
    fr4 = rdf32(param_2 + 8);
    fr6 = fr6 * fr7;
    fr4 = fr4 * fr7;
    wrf32(param_1 + 8, fr4);
    wrf32(param_1 + 4, fr6);
    wrf32(param_1, fr5);

    /* row 1: divide by param_3[1] */
    fr3 = rdf32(param_3 + 4);
    fr7 = 1.0f / fr3;
    fr6 = rdf32(param_2 + 12);
    fr5 = rdf32(param_2 + 16);
    fr4 = rdf32(param_2 + 20);
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(param_1 + 20, fr4);
    wrf32(param_1 + 16, fr5);
    wrf32(param_1 + 12, fr6);

    /* row 2: divide by param_3[2] */
    fr3 = rdf32(param_3 + 8);
    fr7 = 1.0f / fr3;
    fr6 = rdf32(param_2 + 24);
    fr5 = rdf32(param_2 + 28);
    fr4 = rdf32(param_2 + 32);
    fr4 = fr4 * fr7;
    fr5 = fr5 * fr7;
    fr6 = fr6 * fr7;
    wrf32(param_1 + 32, fr4);
    wrf32(param_1 + 28, fr5);
    wrf32(param_1 + 24, fr6);

    return param_1;
}
