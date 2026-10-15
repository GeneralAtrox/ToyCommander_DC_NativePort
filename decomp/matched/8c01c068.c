#include "tc_rt.h"

/* s[0..7] = the words at @(0,r15)..@(28,r15) at the call. */
static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c01c068(u32 param_r4)
{
    TcArgs args;
    u32 sp;
    u32 r0;

    /* sts.l PR,@-r15 : PR is not visible from C, so the saved slot is written as 0. */
    sp = 0x8cffe000u - 4u;
    wr32(sp, 0u);

    /* bsr 0x8c01ca2c, r4 unchanged (nop in delay slot) */
    args.r[0] = param_r4;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    fill_stack_args(&args, sp);
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov r0,r4 ; jmp @r2 with lds.l @r15+,PR in the delay slot (r15 back to entry value) */
    sp = 0x8cffe000u;
    args.r[0] = r0;
    fill_stack_args(&args, sp);
    (void)tc_callf(0x8c01f4ee, &args);
}
