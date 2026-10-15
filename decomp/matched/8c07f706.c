#include "tc_rt.h"

/* Cross product: writes A x B (A = *param_2, B = *param_3, 3 floats each) to param_1[0..2].
 * Stores happen in the original order: [2] first, then [1], then [0]. */
u32 fn_8c07f706(u32 param_1, u32 param_2, u32 param_3)
{
    f32 b0;
    f32 a0;
    f32 b1;
    f32 a1;
    f32 b2;
    f32 a2;
    f32 p1;
    f32 p2;
    f32 p3;
    f32 p4;
    f32 p5;
    f32 p6;
    f32 c0;
    f32 c1;
    f32 c2;

    b0 = rdf32(param_3);
    a0 = rdf32(param_2);
    b1 = rdf32(param_3 + 4);
    a1 = rdf32(param_2 + 4);
    b2 = rdf32(param_3 + 8);
    a2 = rdf32(param_2 + 8);

    p1 = a1 * b0;
    p2 = a1 * b2;
    p3 = a2 * b0;
    p4 = a2 * b1;
    p5 = a0 * b1;
    p6 = a0 * b2;

    c0 = p2 - p4;
    c1 = p3 - p6;
    c2 = p5 - p1;

    wrf32(param_1 + 8, c2);
    wrf32(param_1 + 4, c1);
    wrf32(param_1, c0);
    return param_1;
}
