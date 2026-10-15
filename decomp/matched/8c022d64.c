#include "tc_rt.h"

void fn_8c022d64(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = {0};

    /* mov #-0x1,r4; r5 = param_1; r6 = param_2; r7 = param_3 (reloaded from the stack). */
    args.r[0] = 0xffffffffu;
    args.r[1] = param_1;
    args.r[2] = param_2;
    args.r[3] = param_3;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;

    /* Stack words at the call, r15 = entry - 0x1c: @(0) = param_4 and @(4) = param_5 (pushed
     * copies, which the callee's s0/s1 read). @(8)..@(0x18) are the frame slots still holding
     * param_1..param_5. @(0x1c) is the caller's frame, which this function never reads, so s[7] stays 0. */
    args.s[0] = param_4;
    args.s[1] = param_5;
    args.s[2] = param_1;
    args.s[3] = param_2;
    args.s[4] = param_3;
    args.s[5] = param_4;
    args.s[6] = param_5;

    /* bsr 0x8c022808 */
    (void)tc_call(0x8c022808u, &args);
}
