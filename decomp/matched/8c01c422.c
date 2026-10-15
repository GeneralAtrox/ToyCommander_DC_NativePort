#include "tc_rt.h"

static TcArgs args_r4(u32 r4)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    args.r[0] = r4;
    return args;
}

u32 fn_8c01c422(u32 param_2)
{
    u32 sp = 0x8cffe000u - 16u;
    u32 a;
    s32 v;
    u32 first;
    u32 second;
    f32 f_first;
    f32 f_second;
    TcArgs args;

    args = args_r4(param_2);

    a = (rd32(param_2) + 1u) & 0xfffffffeu;
    wr32(sp, a);
    wr32(param_2, a);
    wr16(sp, rd16(a));
    wr32(param_2, rd32(param_2) + 2u);
    v = (s16)rd16(sp);

    if (v == 196) {
        first = tc_call(0x8c01ca2c, &args);
        wr32(sp, first);
        second = tc_call(0x8c01ca2c, &args);
        return ((s32)rd32(sp) >= (s32)second) ? 1u : 0u;
    }

    f_first = tc_callf(0x8c01c0e8, &args);
    wrf32(sp + 4u, f_first);
    f_second = tc_callf(0x8c01c0e8, &args);
    return (f_second > rdf32(sp + 4u)) ? 0u : 1u;
}
