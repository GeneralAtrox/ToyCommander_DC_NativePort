#include "tc_rt.h"

u32 fn_8c0627f0(u32 param_1, u32 param_2, u32 param_3)
{
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    /* The original first pushes the caller's r13 to 0x8cffdffc; that value is not an input here,
     * so that slot is not modelled. The r6 and r6+12 stores go to the frame slot at r15-8. */
    wr32(0x8cffdff8, param_3);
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
    wr32(0x8cffdff8, param_3 + 12);
    fr9 = rdf32(param_2 + 12);
    fr8 = rdf32(param_2 + 16);
    fr7 = rdf32(param_3 + 12);
    fr5 = rdf32(param_2 + 20);
    fr6 = rdf32(param_3 + 16);
    fr9 = fr9 - fr7;
    fr4 = rdf32(param_3 + 20);
    fr8 = fr8 - fr6;
    fr5 = fr5 - fr4;
    wrf32(param_1 + 20, fr5);
    wrf32(param_1 + 16, fr8);
    wrf32(param_1 + 12, fr9);
    fr8 = rdf32(param_2 + 24);
    fr7 = rdf32(param_3 + 24);
    fr9 = rdf32(param_2 + 28);
    fr6 = rdf32(param_3 + 28);
    fr8 = fr8 - fr7;
    fr5 = rdf32(param_2 + 32);
    fr4 = rdf32(param_3 + 32);
    fr9 = fr9 - fr6;
    fr5 = fr5 - fr4;
    wrf32(param_1 + 32, fr5);
    wrf32(param_1 + 28, fr9);
    wrf32(param_1 + 24, fr8);
    return param_1;
}
