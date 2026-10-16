#include "tc_rt.h"

/* Callee stack arguments: the words at @(0,r15)..@(28,r15) at the call. */
static void load_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + i * 4);
    }
}

s32 fn_8c04f7b0(u32 param_r4, u32 param_r5)
{
    TcArgs args = {0};
    /* r15 = 0x8cffe000 - 4 (sts.l PR,@-r15) - 512 (add r0,r15 with r0 = -0x200) */
    u32 sp = 0x8cffe000u - 4u - 512u;

    /* jsr @r3 -> 0x8c067e88: r0 = sp + 256, r1 = param_r4 */
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.rlo[0] = sp + 256u;
    args.rlo[1] = param_r4;
    load_stack_args(&args, sp);
    tc_call(0x8c067e88u, &args);

    /* jsr @r2 -> 0x8c067e88: r0 = sp, r1 = param_r5 */
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.rlo[0] = sp;
    args.rlo[1] = param_r5;
    load_stack_args(&args, sp);
    tc_call(0x8c067e88u, &args);

    /* bsr 0x8c04f77c with r4 = sp + 256 */
    args.r[0] = sp + 256u;
    args.r[1] = param_r5;
    load_stack_args(&args, sp);
    tc_call(0x8c04f77c, &args);

    /* bsr 0x8c04f77c with r4 = sp */
    args.r[0] = sp;
    args.r[1] = param_r5;
    load_stack_args(&args, sp);
    tc_call(0x8c04f77c, &args);

    /* jsr @r3 -> 0x8c067ee0: r4 = sp + 256, r5 = sp */
    args.r[0] = sp + 256u;
    args.r[1] = sp;
    load_stack_args(&args, sp);
    return (s32)tc_call(0x8c067ee0u, &args);
}
