#include "tc_rt.h"

u32 fn_8c03cac4(u32 param_1, u32 param_2, u32 param_3)
{
    f32 b0 = rdf32(param_3);
    f32 a0 = rdf32(param_2);
    f32 b1 = rdf32(param_3 + 4);
    f32 a1 = rdf32(param_2 + 4);
    f32 b2 = rdf32(param_3 + 8);
    f32 a2 = rdf32(param_2 + 8);

    f32 a1b0 = a1 * b0;
    f32 a1b2 = a1 * b2;
    f32 a2b0 = a2 * b0;
    f32 a2b1 = a2 * b1;
    f32 a0b1 = a0 * b1;
    f32 a0b2 = a0 * b2;

    f32 c0 = a1b2 - a2b1;
    f32 c1 = a2b0 - a0b2;
    f32 c2 = a0b1 - a1b0;

    wrf32(param_1 + 8, c2);
    wrf32(param_1 + 4, c1);
    wrf32(param_1, c0);
    return param_1;
}
