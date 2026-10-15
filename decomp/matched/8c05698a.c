#include "tc_rt.h"

void fn_8c05698a(f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    TcArgs args;
    u32 r0;

    args.r[0] = 0x000e1000;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = param_fr6;
    args.fr[3] = param_fr7;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    r0 = tc_call(0x8c04f0cc, &args);

    args.r[0] = r0;
    (void)tc_call(0x8c05683e, &args);
}
