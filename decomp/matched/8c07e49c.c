#include "tc_rt.h"

u32 fn_8c07e49c(f32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 r5 = param_3;
    u32 r6 = param_4;
    u32 r7;
    f32 fr0, fr5, fr6, fr7, fr8, fr9, fr10;

    fr9 = rdf32(r5);
    r5 += 4;
    r7 = param_2;
    fr7 = rdf32(r6);
    r6 += 4;
    r7 += 8;
    fr10 = rdf32(r5);
    r5 += 4;
    fr8 = rdf32(r6);
    r6 += 4;
    fr6 = rdf32(r5);
    fr5 = rdf32(r6);
    fr0 = param_1;
    fr10 = fr0 * fr8 + fr10;
    fr6 = fr0 * fr5 + fr6;
    fr9 = fr0 * fr7 + fr9;
    wrf32(r7, fr6);
    r7 -= 4;
    wrf32(r7, fr10);
    wrf32(param_2, fr9);
    return param_2;
}
