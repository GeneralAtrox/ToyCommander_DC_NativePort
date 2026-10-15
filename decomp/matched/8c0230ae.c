#include "tc_rt.h"

void fn_8c0230ae(u32 param_r4)
{
    TcArgs args;
    args.r[0] = param_r4;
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
    /* jmp @r3 to 0x8c049d7a: tail call, r4 passed through unchanged */
    (void)tc_call(0x8c049d7au, &args);
}
