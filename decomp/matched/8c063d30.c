#include "tc_rt.h"

u32 fn_8c063d30(u32 param_2, u32 param_3)
{
    TcArgs args1 = {{param_3, 0, 0, 0}, {0}, {0}, {0}};
    TcArgs args2;
    TcArgs args3;
    f32 sqrt_val;
    f32 a;
    f32 c;
    f32 k;
    f32 abs_a;
    f32 t;
    f32 p0;
    f32 p1;
    f32 p2;
    f32 m0;
    f32 m1;
    f32 m2;
    u32 v0;
    u32 v1;
    u32 v2;

    sqrt_val = sh4_fsqrt_rm(tc_callf(0x8c0612e4, &args1));

    args2 = (TcArgs){{0}, {sqrt_val}, {0}, {0}};
    a = tc_callf(0x8c06824c, &args2);

    args3 = (TcArgs){{0}, {sqrt_val}, {0}, {0}};
    c = tc_callf(0x8c082b6c, &args3);

    wrf32(param_2 + 12, c);

    k = rdf32(0x8c063fd0);
    abs_a = (a < 0.0f) ? -a : a;

    if (k > abs_a) {
        v0 = rd32(param_3);
        v1 = rd32(param_3 + 4);
        wr32(param_2, v0);
        wr32(param_2 + 4, v1);
        v2 = rd32(param_3 + 8);
        wr32(param_2 + 8, v2);
    } else {
        t = a / sqrt_val;
        p0 = rdf32(param_3);
        p1 = rdf32(param_3 + 4);
        p2 = rdf32(param_3 + 8);
        m2 = p2 * t;
        m1 = p1 * t;
        m0 = p0 * t;
        wrf32(param_2 + 8, m2);
        wrf32(param_2 + 4, m1);
        wrf32(param_2, m0);
    }

    return param_2;
}
