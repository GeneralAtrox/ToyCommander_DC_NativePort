#include "tc_rt.h"

u32 fn_8c0637d2(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {{param_2, param_3, 0, 0}, {0}};
    f32 a0, a1, a2, a3;
    f32 b0, b1, b2, b3;
    f32 p1, p2, p3, p4, p5, p6;
    f32 x, y, z;
    f32 x1, y1, z1;
    f32 x2, y2, z2;
    f32 prod, ret, out3;

    a0 = rdf32(param_2);
    b0 = rdf32(param_3);
    a1 = rdf32(param_2 + 4);
    b1 = rdf32(param_3 + 4);
    a2 = rdf32(param_2 + 8);
    b2 = rdf32(param_3 + 8);
    a3 = rdf32(param_2 + 12);
    b3 = rdf32(param_3 + 12);

    p1 = a1 * b0;
    p2 = a1 * b2;
    p3 = a2 * b0;
    p4 = a2 * b1;
    p5 = a0 * b1;
    p6 = a0 * b2;
    x = p2 - p4;
    z = p5 - p1;
    y = p3 - p6;

    x1 = x + b3 * a0;
    z1 = z + b3 * a2;
    y1 = y + b3 * a1;

    x2 = x1 + a3 * b0;
    y2 = y1 + a3 * b1;
    z2 = z1 + a3 * b2;

    prod = a3 * b3;
    ret = tc_callf(0x8c0612ccu, &args);
    out3 = prod - ret;

    wrf32(param_1 + 12, out3);
    wrf32(param_1, x2);
    wrf32(param_1 + 4, y2);
    wrf32(param_1 + 8, z2);
    return param_1;
}
