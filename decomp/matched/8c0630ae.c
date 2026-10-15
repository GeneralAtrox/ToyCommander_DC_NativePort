#include "tc_rt.h"

/* Calls a function with integer arguments in r4..r6. The stack words at
 * @(0,r15)..@(28,r15) of the caller's frame (sp) are passed as the callee's
 * stack arguments, and the float argument registers are zero. */
static u32 call_int(u32 target, u32 sp, u32 r4, u32 r5, u32 r6)
{
    TcArgs args;
    u32 i;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(sp + 4u * i);
    }
    return tc_call(target, &args);
}

void fn_8c0630ae(u32 param_1, u32 param_2, u32 param_r5)
{
    u32 sp;
    u32 r13;
    u32 saved;

    /* r15 is 0x8cffe000 at entry; the prologue (saved r13, saved PR, and
     * add #-0x28) leaves the frame base 0x30 below it. */
    sp = 0x8cffe000u - 0x30u;
    r13 = param_1;

    wr32(sp, param_2);
    (void)call_int(0x8c062310u, sp, sp + 4u, param_r5, param_2);

    saved = rd32(sp);
    (void)call_int(0x8c062cec, sp, r13, saved, param_2);

    (void)call_int(0x8c06161cu, sp, r13, r13, sp + 4u);

    (void)call_int(0x8c062e1eu, sp, sp + 4u, sp + 4u, sp + 4u);

    (void)call_int(0x8c06161cu, sp, r13, sp + 4u, r13);
}
