#include "tc_rt.h"

u32 fn_8c04ca6e(u32 param_r4)
{
    TcArgs args;
    u32 sp;
    u32 k;

    /* sts.l PR,@-r15 leaves r15 = 0x8cffe000 - 4 (the PR slot is not visible here).
       mov.l r3,@-r15 with r3 = 0x8c0df504 leaves r15 = 0x8cffe000 - 8 and stores r3 there. */
    sp = 0x8cffe000u - 8u;
    wr32(sp, 0x8c0df504u);

    /* bsr 0x8c04cc28 with r4 = param_r4 (unchanged), r5 = r6 = r7 = 0 */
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

    /* stack arguments: s[k] = word at @(4k,r15) at the call */
    args.s[0] = 0x8c0df504u;
    for (k = 1u; k < 8u; k++) {
        args.s[k] = rd32(sp + 4u * k);
    }

    (void)tc_call(0x8c04cc28u, &args);

    /* r0 = literal 0x8c0df504 (global 8c0df504) */
    return 0x8c0df504u;
}
