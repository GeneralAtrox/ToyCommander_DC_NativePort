#include "tc_rt.h"

/* Fill the callee's stack-argument words from the caller's frame, @(0,r15)..@(28,r15). */
static void set_stack_args(TcArgs *args, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

s32 fn_8c01c22e(u32 param_1)
{
    TcArgs args = {0};
    u32 sp;
    u32 r0_first;
    u32 r0_second;

    /* sts.l PR,@-r15: the saved PR value is not visible to this code, so that store is not reproduced. */
    /* add #-0x8,r15: r15 = 0x8cffe000 - 4 - 8 */
    sp = 0x8cffdff4u;

    /* bsr 0x8c01ca2c, delay slot mov.l r4,@r15 */
    wr32(sp, param_1);
    args.r[0] = param_1;
    set_stack_args(&args, sp);
    r0_first = tc_call(0x8c01ca2cu, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(sp + 4u, r0_first);

    /* bsr 0x8c01ca2c, delay slot mov.l @r15,r4 */
    args.r[0] = rd32(sp);
    set_stack_args(&args, sp);
    r0_second = tc_call(0x8c01ca2cu, &args);

    /* mov r0,r4; mov.l @(0x4,r15),r0; rts; sub r4,r0 */
    return (s32)(r0_first - r0_second);
}
