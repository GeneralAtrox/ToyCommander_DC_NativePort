#include "tc_rt.h"

u32 fn_8c062e62(u32 param_1, u32 param_2)
{
    f32 x0 = rdf32(param_2 + 0x00);
    f32 x1 = rdf32(param_2 + 0x04);
    f32 x2 = rdf32(param_2 + 0x08);
    f32 x3 = rdf32(param_2 + 0x0c);
    f32 x4 = rdf32(param_2 + 0x10);
    f32 x5 = rdf32(param_2 + 0x14);
    f32 x6 = rdf32(param_2 + 0x18);
    f32 x7 = rdf32(param_2 + 0x1c);
    f32 x8 = rdf32(param_2 + 0x20);

    f32 p0 = x4 * x8;
    f32 q0 = x5 * x7;
    f32 y0 = p0 - q0;

    f32 p1 = x5 * x6;
    f32 q1 = x3 * x8;
    f32 y1 = p1 - q1;

    f32 p2 = x3 * x7;
    f32 q2 = x4 * x6;
    f32 y2 = p2 - q2;

    f32 p3 = x2 * x7;
    f32 q3 = x1 * x8;
    f32 y3 = p3 - q3;

    f32 p4 = x0 * x8;
    f32 q4 = x6 * x2;
    f32 y4 = p4 - q4;

    f32 p5 = x1 * x6;
    f32 q5 = x0 * x7;
    f32 y5 = p5 - q5;

    f32 p6 = x1 * x5;
    f32 q6 = x4 * x2;
    f32 y6 = p6 - q6;

    f32 p7 = x2 * x3;
    f32 q7 = x0 * x5;
    f32 y7 = p7 - q7;

    f32 p8 = x0 * x4;
    f32 q8 = x1 * x3;
    f32 y8 = p8 - q8;

    wrf32(param_1 + 0x00, y0);
    wrf32(param_1 + 0x04, y1);
    wrf32(param_1 + 0x08, y2);
    wrf32(param_1 + 0x0c, y3);
    wrf32(param_1 + 0x10, y4);
    wrf32(param_1 + 0x14, y5);
    wrf32(param_1 + 0x18, y6);
    wrf32(param_1 + 0x1c, y7);
    wrf32(param_1 + 0x20, y8);

    return param_1;
}
