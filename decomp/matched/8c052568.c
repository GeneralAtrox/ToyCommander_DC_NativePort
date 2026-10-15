#include "tc_rt.h"

void fn_8c052568(f32 param_1, f32 param_2, f32 param_3, u32 param_4)
{
    u32 r13;
    f32 a;
    f32 b;
    TcArgs args = {0};

    r13 = param_4;
    if (r13 == 0) {
        r13 = 0x8c0fc35cu;
    }
    if (param_2 != 0.0f) {
        wrf32(r13 + 0x18u, param_2);
    }
    if (param_3 != 0.0f) {
        wrf32(r13 + 0x1cu, param_3);
    }
    if (param_1 == 0.0f) {
        a = rdf32(r13 + 0x10u);
        b = rdf32(r13 + 0x18u);
        b = b * a;
        wrf32(r13 + 0x20u, b);
        a = rdf32(r13 + 0x10u);
        b = rdf32(r13 + 0x1cu);
        b = b * a;
        wrf32(r13 + 0x24u, b);
    } else {
        args.r[0] = r13;
        args.fr[0] = param_1;
        args.fr[1] = param_2;
        args.fr[2] = param_3;
        (void)tc_call(0x8c0524dcu, &args);
    }
    wr32(0x8c0fc384u, r13);
}
