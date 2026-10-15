#include "tc_rt.h"

void fn_8c04112c(u32 param_r4)
{
    /* Argument registers as the original sets them before jsr @r2:
     * r4 is passed through, r5 = 0x8c040e98, r6 = 0, r7 = 0x8c040f38.
     * The stack push/pop of PR and r3 is not modelled (no stack pointer is given). */
    TcArgs args;

    args.r[0] = param_r4;
    args.r[1] = 0x8c040e98u;
    args.r[2] = 0u;
    args.r[3] = 0x8c040f38u;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    /* Stack arguments: the two mov.l r3,@-r15 pushes before the jsr store 0 at
     * @(0,r15) and @(4,r15). Words above that are not stored by the original and
     * the callee takes only six parameters, so they are left at 0. */
    args.s[0] = 0u;
    args.s[1] = 0u;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;

    (void)tc_call(0x8c065d24u, &args);
}
