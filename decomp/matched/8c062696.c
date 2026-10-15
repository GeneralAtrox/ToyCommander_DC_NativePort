#include "tc_rt.h"

u32 fn_8c062696(u32 param_1, u32 param_2, u32 param_3)
{
    /* Memory accesses are kept in the original interleaved order. */
    f32 b0 = rdf32(param_3);
    f32 a0 = rdf32(param_2);
    f32 a1 = rdf32(param_2 + 4);
    f32 a2 = rdf32(param_2 + 8);
    wrf32(param_1 + 8, a2 * b0);
    wrf32(param_1 + 4, a1 * b0);
    wrf32(param_1, a0 * b0);

    f32 b1 = rdf32(param_3 + 4);
    f32 a3 = rdf32(param_2 + 12);
    f32 a4 = rdf32(param_2 + 16);
    f32 a5 = rdf32(param_2 + 20);
    wrf32(param_1 + 20, a5 * b1);
    wrf32(param_1 + 16, a4 * b1);
    wrf32(param_1 + 12, a3 * b1);

    f32 a6 = rdf32(param_2 + 24);
    f32 b2 = rdf32(param_3 + 8);
    f32 a7 = rdf32(param_2 + 28);
    f32 a8 = rdf32(param_2 + 32);
    wrf32(param_1 + 32, a8 * b2);
    wrf32(param_1 + 28, a7 * b2);
    wrf32(param_1 + 24, a6 * b2);

    return param_1;
}
