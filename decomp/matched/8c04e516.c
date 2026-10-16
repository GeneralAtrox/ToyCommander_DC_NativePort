#include "tc_rt.h"

u32 fn_8c04e516(u32 param_r4, u32 param_r5, u32 param_r6)
{
    TcArgs args;

    /* Original: add #-4,r15; mov.l r4,@r15; jmp @r3 (8c06e2e4); _add #4,r15.
     * The stack slot write is below SP and is not modelled. The jmp is a tail call:
     * r4-r6 pass through unchanged, and the callee's r0 is discarded. */
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = param_r6;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    return tc_call(0x8c06e2e4u, &args);
}
