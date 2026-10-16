#include "tc_rt.h"

u32 fn_8c016ff0(s32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 base;
    u32 r7;
    f32 fr2;

    base = (u32)param_1;
    args.r[1] = rd32(base + 0x21cu);
    args.r[0] = rd32(base + 0x218u);
    args.r[2] = param_3;
    r7 = tc_call(0x8c0394fcu, &args);
    if (r7 != 0u) {
        fr2 = rdf32(r7 + 4u);
        if (fr2 > 0.0f) {
            args.r[0] = base;
            args.r[1] = param_2;
            args.r[2] = param_3;
            args.r[3] = r7;
            tc_call(0x8c0479bcu, &args);
        }
    }
    args.r[0] = base;
    args.r[1] = param_2;
    args.r[2] = param_3;
    tc_call(0x8c016e8eu, &args);
    args.r[0] = base;
    return tc_call(0x8c016dc0u, &args);
}
