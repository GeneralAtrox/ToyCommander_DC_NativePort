#include "tc_rt.h"

void fn_8c060dd8(u32 param_1)
{
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    /* global 8c0fd5a4 (three floats), global 8c0fd5fc (scale), global 8c0fd5e0 (addend) */
    fr6 = rdf32(0x8c0fd5a4u);
    fr7 = rdf32(0x8c0fd5fcu);
    fr5 = rdf32(0x8c0fd5a4u + 4u);
    fr7 = -fr7;
    fr6 = fr6 * fr7;
    fr4 = rdf32(0x8c0fd5a4u + 8u);
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(param_1 + 8u, fr4);
    wrf32(param_1 + 4u, fr5);
    wrf32(param_1, fr6);

    fr7 = rdf32(param_1);
    fr9 = rdf32(0x8c0fd5e0u);
    fr6 = rdf32(param_1 + 4u);
    fr8 = rdf32(0x8c0fd5e0u + 4u);
    fr4 = rdf32(param_1 + 8u);
    fr5 = rdf32(0x8c0fd5e0u + 8u);
    fr9 = fr9 + fr7;
    fr8 = fr8 + fr6;
    fr5 = fr5 + fr4;
    wrf32(param_1 + 8u, fr5);
    wrf32(param_1 + 4u, fr8);
    wrf32(param_1, fr9);
}
