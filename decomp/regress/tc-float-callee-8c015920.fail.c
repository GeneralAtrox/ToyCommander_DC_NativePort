#include "tc_rt.h"

void fn_8c015920(u32 param_1, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    TcArgs args;

    args.r[0] = 0x8c0c6c4c;
    args.r[1] = param_1;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5 + 1.0f;
    args.fr[2] = param_fr6;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    tc_call(0x8c015644, &args);
}
