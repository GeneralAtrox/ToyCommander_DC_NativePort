#include "tc_rt.h"

u32 fn_8c01cce4(u32 param_1)
{
    TcArgs args;

    /* sts.l PR,@-r15 is not modelled: PR is not an input to this function, and the
       value saved and restored there has no observable effect on r0, the calls or the
       other registers. */
    /* mov.l r5,@r15 (r15 = 0x8cffdff8 after add #-4,r15) */
    wr32(0x8cffdff8u, param_1);

    /* jsr @r3 with r4 = r5 (0x8c04307c) */
    args.r[0] = param_1;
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
    (void)tc_call(0x8c04307cu, &args);

    /* mov #0x0,r0 in the rts delay slot */
    return 0;
}
