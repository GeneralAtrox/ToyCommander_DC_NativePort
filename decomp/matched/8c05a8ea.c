#include "tc_rt.h"

void fn_8c05a8ea(s32 param_1, u32 param_2)
{
    u32 r6 = (u32)param_1 + 0x24u;
    f32 fr9 = rdf32(param_2);
    f32 fr6 = rdf32(r6);
    f32 fr8 = rdf32(param_2 + 4u);
    f32 fr5 = rdf32(r6 + 4u);
    fr6 = fr6 + fr9;
    f32 fr4 = rdf32(param_2 + 8u);
    f32 fr7 = rdf32(r6 + 8u);
    fr5 = fr5 + fr8;
    fr7 = fr7 + fr4;
    wrf32(r6 + 8u, fr7);
    wrf32(r6 + 4u, fr5);
    wrf32(r6, fr6);
}
