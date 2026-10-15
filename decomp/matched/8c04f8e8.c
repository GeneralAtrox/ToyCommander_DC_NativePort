#include "tc_rt.h"

void fn_8c04f8e8(u32 param_r4)
{
    TcArgs args;
    u32 i;

    args.r[0] = param_r4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    for (i = 0; i < 4; i++) {
        args.rlo[i] = 0;
    }
    /* jmp @r3 with r3 = 0x8c04f102: tail call, r4 passed through unchanged */
    (void)tc_call(0x8c04f102u, &args);
}
