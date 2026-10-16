#include "tc_rt.h"

void fn_8c082c5c(u32 param_r4, u32 param_r5)
{
    TcArgs args;
    u32 i;

    for (i = 0; i < 4; i++) {
        args.r[i] = 0;
        args.rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = 0;
    }

    /* mov r4,r0 ; mov r5,r1 ; jsr @r3 (0x8c067e88) */
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.rlo[0] = param_r4;
    args.rlo[1] = param_r5;
    (void)tc_call(0x8c067e88u, &args);
}
