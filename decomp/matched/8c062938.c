#include "tc_rt.h"

f32 fn_8c062938(void)
{
    TcArgs args;
    f32 fr4;

    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0;
    args.s[1] = 0;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    args.rlo[0] = 0;
    args.rlo[1] = 0;
    args.rlo[2] = 0;
    args.rlo[3] = 0;

    fr4 = tc_callf(0x8c0612e4, &args);
    fr4 = sh4_fsqrt_rm(fr4);
    return fr4;
}
