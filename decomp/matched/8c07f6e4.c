#include "tc_rt.h"

u32 fn_8c07f6e4(f32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 r4 = param_2;
    u32 r5 = param_3;
    u32 r6 = param_4;
    u32 r7;
    f32 fr0;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;

    fr9 = rdf32(r5);
    r5 += 4;
    r7 = r4;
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
    fr10 = fr10 + fr0 * fr8;
    fr6 = fr6 + fr0 * fr5;
    fr9 = fr9 + fr0 * fr7;
    wrf32(r7, fr6);
    r7 -= 4;
    wrf32(r7, fr10);
    wrf32(r4, fr9);
    return r4;
}
