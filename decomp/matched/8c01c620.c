#include "tc_rt.h"

s32 fn_8c01c620(u32 param_r4)
{
    TcArgs args;
    u32 uVar1;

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

    /* sts.l PR,@-r15 is not reproduced: PR (the return address) is not visible to C. */

    /* bsr 0x8c01ca2c (r4 unchanged) */
    uVar1 = tc_call(0x8c01ca2c, &args);

    /* jmp @r2 with r2 = 0x8c01f7f0; r4 = -1, r5 = r0 from the call above */
    args.r[0] = 0xffffffffu;
    args.r[1] = uVar1;
    return (s32)tc_call(0x8c01f7f0, &args);
    
}
