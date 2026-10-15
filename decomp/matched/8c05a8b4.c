#include "tc_rt.h"

u32 fn_8c05a8b4(u32 param_1, u32 param_2, u32 param_3)
{
    f32 b0;
    f32 b1;
    f32 b2;
    f32 a0;
    f32 a1;
    f32 a2;
    f32 a1b2;
    f32 a2b1;
    f32 a2b0;
    f32 a0b2;
    f32 a0b1;
    f32 a1b0;
    f32 x;
    f32 y;
    f32 z;

    b0 = rdf32(param_3);
    b1 = rdf32(param_3 + 4);
    b2 = rdf32(param_3 + 8);
    a0 = rdf32(param_2);
    a1 = rdf32(param_2 + 4);
    a2 = rdf32(param_2 + 8);

    a1b2 = a1 * b2;
    a2b1 = a2 * b1;
    x = a1b2 - a2b1;

    a2b0 = a2 * b0;
    a0b2 = a0 * b2;
    y = a2b0 - a0b2;

    a0b1 = a0 * b1;
    a1b0 = a1 * b0;
    z = a0b1 - a1b0;

    wrf32(param_1 + 8, z);
    wrf32(param_1 + 4, y);
    wrf32(param_1, x);
    return param_1;
}
