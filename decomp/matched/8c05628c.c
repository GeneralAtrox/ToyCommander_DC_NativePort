#include "tc_rt.h"

void fn_8c05628c(s32 param_1, u32 param_r4)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 p;
    f32 a;
    f32 b;

    if (param_1 == 0) {
        return;
    }
    p = (u32)param_1;
    a = rdf32(p + 0x2c);
    b = rdf32(p + 0x28);
    args.r[0] = param_r4;
    args.r[1] = p;
    args.r[2] = p;
    args.fr[0] = b;
    args.fr[1] = a;
    tc_call(0x8c056268u, &args);
}
