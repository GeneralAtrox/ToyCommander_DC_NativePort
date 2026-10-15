#include "tc_rt.h"

u32 fn_8c070a6e(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7)
{
    TcArgs args;
    u32 r0;

    /* sts.l PR,@-r15 : the saved PR is not visible through the runtime API */
    wr32(0x8cffe000u - 4u, 0u);

    /* bsr 0x8c0708d8 with r4..r7 unchanged */
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = param_r6;
    args.r[3] = param_r7;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0u;
    args.s[1] = 0u;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;
    args.rlo[0] = 0u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;
    r0 = tc_call(0x8c0708d8u, &args);

    /* mov.l r0,@r2 with r2 = 0x8c0fc3c0 */
    wr32(0x8c0fc3c0u, r0);

    /* lds.l @r15+,PR ; rts ; mov #0,r0 */
    return 0;
}
