#include "tc_rt.h"

void fn_8c06eb86(s32 param_1, u32 param_r4)
{
    TcArgs args;
    u32 r4;
    u32 r2;

    /* sts.l PR,@-r15: the saved PR is not visible to this code (no accessor), so it is not written. */

    /* tst r5,r5 ; bt end */
    if (param_1 == 0) {
        return;
    }

    /* bsr 0x8c06e994 with r4, r5 unchanged */
    args.r[0] = param_r4;
    args.r[1] = (u32)param_1;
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
    r4 = tc_call(0x8c06e994u, &args);

    /* tst r4,r4 ; bt end */
    if (r4 == 0) {
        return;
    }

    /* mov.l @(0xc,r4),r2 ; cmp/gt r5,r2 (r5 = 1) ; bf end */
    r2 = rd32(r4 + 0xc);
    if ((s32)r2 > 1) {
        /* mov.l r5,@(0xc,r4) with r5 = 1 */
        wr32(r4 + 0xc, 1u);
    }
}
