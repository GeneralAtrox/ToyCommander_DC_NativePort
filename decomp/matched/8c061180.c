#include "tc_rt.h"

void fn_8c061180(u32 param_1, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    TcArgs args;
    union {
        u32 u;
        f32 f;
    } fr4;

    fr4.u = param_1;

    args.r[0] = param_4;
    args.r[1] = param_5;
    args.r[2] = param_6;
    args.r[3] = param_6;
    args.fr[0] = fr4.f;
    tc_call(0x8c061aac, &args);

    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = -fr4.f;
    (void)tc_callf(0x8c061be4, &args);

    args.r[0] = param_3;
    (void)tc_call(0x8c061c18, &args);

    (void)tc_call(0x8c0610da, &args);
}
