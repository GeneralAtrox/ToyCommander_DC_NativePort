#include "tc_rt.h"

s32 fn_8c01c948(u32 param_r4)
{
    TcArgs args;
    TcArgs tail;
    u32 r0;

    /* sts.l PR,@-r15: the saved PR is not visible through the runtime API. */

    /* bsr 0x8c01ca2c, r4 unchanged */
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
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov r0,r4; jmp @r2 (0x8c0253f8); delay slot restores PR */
    tail.r[0] = r0;
    tail.r[1] = 0;
    tail.r[2] = 0;
    tail.r[3] = 0;
    tail.fr[0] = 0.0f;
    tail.fr[1] = 0.0f;
    tail.fr[2] = 0.0f;
    tail.fr[3] = 0.0f;
    tail.fr[4] = 0.0f;
    tail.fr[5] = 0.0f;
    tail.fr[6] = 0.0f;
    tail.fr[7] = 0.0f;
    tail.s[0] = 0;
    tail.s[1] = 0;
    tail.s[2] = 0;
    tail.s[3] = 0;
    tail.s[4] = 0;
    tail.s[5] = 0;
    tail.s[6] = 0;
    tail.s[7] = 0;
    tail.rlo[0] = 0;
    tail.rlo[1] = 0;
    tail.rlo[2] = 0;
    tail.rlo[3] = 0;
    return (s32)tc_call(0x8c0253f8, &tail);
}
