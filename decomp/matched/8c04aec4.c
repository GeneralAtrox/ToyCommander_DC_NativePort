#include "tc_rt.h"

u32 fn_8c04aec4(u32 param_1)
{
    TcArgs args;

    /* add #-0x4,r15 / mov.l r4,@r15 (scratch stack slot, r15 not exposed) and
       add #0x4,r15 in the delay slot are not modelled. */
    args.r[0] = 0x8c0a755c;
    args.r[1] = param_1;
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
    /* jmp @r3 with r3 = 0x8c06ebc4: tail call, result discarded for void. */
    return tc_call(0x8c06ebc4, &args);
}
