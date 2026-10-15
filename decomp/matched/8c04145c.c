#include "tc_rt.h"

/* Copies the eight words at @(0,sp)..@(28,sp) into the call's stack arguments. */
static void set_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

/* The original's error-message calls also push printf-style arguments on the stack.
 * Those pushes are written to guest memory and passed as stack arguments (s0, s1). */
s32 fn_8c04145c(u32 param_1, u32 param_2, s32 param_3)
{
    TcArgs args = {0};
    /* r15 is 0x8cffe000 at entry. The prologue pushes r9..r13 and PR, then subtracts 4,
     * leaving r15 at sp. The pushed values are not modelled. */
    u32 sp = 0x8cffe000u - 28u;
    u32 r13 = param_2;
    u32 r11;
    u32 r10;
    u32 r0;

    wr32(sp, param_1);
    args.r[0] = param_1;
    args.r[1] = param_2;
    args.r[2] = 0x8c0d6478u;
    set_stack_args(&args, sp);
    r0 = tc_call(0x8c041202u, &args);
    if (r0 == 0) {
        /* Error: Can't load Header GHQ file index %d */
        wr32(sp - 4u, r13);
        wr32(sp - 8u, 0x8c09fc50u);
        args.r[0] = 0x8c09fbd0u;
        args.r[1] = 0x227u;
        args.r[2] = 0x8c0d6478u;
        set_stack_args(&args, sp - 8u);
        (void)tc_call(0x8c0163e6u, &args);
        return 0;
    }

    r11 = (u32)param_3;
    r10 = rd32(0x8c0d6478u);
    if (((u32)param_3 + r10) >= rd32(0x8c0d6450u)) {
        /* Error Resource Buffer too small (%d needed) ! */
        r10 = ((u32)param_3 + r10) - rd32(0x8c0d6474u);
        wr32(sp - 4u, r10);
        wr32(sp - 8u, 0x8c09fbfcu);
        args.r[0] = 0x8c09fbd0u;
        args.r[1] = 0x21bu;
        args.r[2] = 0x8c0d6478u;
        set_stack_args(&args, sp - 8u);
        (void)tc_call(0x8c0163e6u, &args);
    }

    args.r[0] = rd32(sp);
    args.r[1] = 0x8c0d6478u;
    args.r[2] = r11;
    set_stack_args(&args, sp);
    r0 = tc_call(0x8c0412b4u, &args);
    r11 = r0;
    if (r11 == 0) {
        /* Error Reading GHQ file index %d. */
        wr32(sp - 4u, r13);
        wr32(sp - 8u, 0x8c09fc2cu);
        args.r[0] = 0x8c09fbd0u;
        args.r[1] = 0x221u;
        set_stack_args(&args, sp - 8u);
        (void)tc_call(0x8c0163e6u, &args);
    }
    return (s32)r11;
}
