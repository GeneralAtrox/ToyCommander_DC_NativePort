#include "tc_rt.h"

u32 fn_8c01d474(u32 param_1)
{
    TcArgs args;
    u32 r0;

    /* mov.l r8,@-r15 / sts.l PR,@-r15 / add #-4,r15: the saved r8 and PR
       slots are not written here (their entry values are not runtime state). */

    /* mov.l r4,@r15 */
    wr32(0x8cffdff4u, param_1);

    /* mov #4,r5 ; _mov.l @r4,r4 ; jsr @r3 (0x8c016344) */
    args.r[0] = rd32(param_1);
    args.r[1] = 4;
    args.r[2] = 0;
    args.r[3] = 0;
    args.s[0] = 0;
    args.s[1] = 0;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.rlo[0] = 0;
    args.rlo[1] = 0;
    args.rlo[2] = 0;
    args.rlo[3] = 0;
    r0 = tc_call(0x8c016344u, &args);

    /* mov.l r0,@r8 (r8 = original r4) */
    wr32(param_1, r0);

    /* mov #0,r0 ; epilogue (add/lds.l/mov.l restore), rts */
    return 0;
}
