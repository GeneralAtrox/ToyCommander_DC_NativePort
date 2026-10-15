#include "tc_rt.h"

void fn_8c0292dc(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = {0};

    /* The original spills r4-r7 and fr4/fr5 to the stack and reloads them unchanged,
     * so the values are passed through directly. */
    args.r[0] = 0x8c0fc56c;
    args.r[1] = param_r5;
    args.r[2] = param_r6;
    args.r[3] = param_r7;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    tc_call(0x8c0553fc, &args);

    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = param_r6;
    args.r[3] = param_r7;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    tc_call(0x8c029034, &args);
}
