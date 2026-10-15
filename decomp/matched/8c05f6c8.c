#include "tc_rt.h"

u32 fn_8c05f6c8(u32 param_1, u32 param_2)
{
    TcArgs args;
    u32 sp = 0x8cffe000u - 0x8u;

    /* add #-0x8,r15 ; mov.l r4,@(0x4,r15) ; mov.l r5,@r15 */
    wr32(sp + 0x4u, param_1);
    wr32(sp, param_2);

    /* mov.l @r15,r4 ; mov.l @(0x4,r15),r5 : arguments are swapped */
    args.r[0] = param_2;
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

    /* bra 0x8c05f1a6 ; _add #0x8,r15 (delay slot): tail call */
    return tc_call(0x8c05f1a6u, &args);
}
