#include "tc_rt.h"

/* 0x8c01ca2c: the original passes only r4 = param_1 to it. Returns r0. */
static u32 call_ca2c(u32 param_1)
{
    TcArgs args = {0};
    args.r[0] = param_1;
    return tc_call(0x8c01ca2c, &args);
}

u32 fn_8c01d502(u32 param_1)
{
    TcArgs args = {0};
    /* r15 at entry is 0x8cffe000. The prologue pushes r13 and PR (-8) and does add #-0x14 (-0x14). */
    u32 sp = 0x8cffe000u - 0x1cu;
    u32 r0;
    u32 r2;

    /* Five results go to the locals at sp+0..sp+0x10. */
    r0 = call_ca2c(param_1);
    wr32(sp + 0x0u, r0);
    r0 = call_ca2c(param_1);
    wr32(sp + 0x4u, r0);
    r0 = call_ca2c(param_1);
    wr32(sp + 0x8u, r0);
    r0 = call_ca2c(param_1);
    wr32(sp + 0xcu, r0);
    r0 = call_ca2c(param_1);
    wr32(sp + 0x10u, r0);

    /* Sixth result is pushed to sp-4 (mov.l r0,@-r15). */
    r0 = call_ca2c(param_1);
    sp -= 0x4u;
    wr32(sp, r0);

    /* r2 = the fifth local, pushed to sp-8 as the callee's s0. */
    r2 = rd32(sp + 0x14u);
    sp -= 0x4u;
    wr32(sp, r2);

    /* r5, r6, r7 = locals 2..4. The delay slot then sets r4 = local 1. */
    args.r[1] = rd32(sp + 0xcu);
    args.r[2] = rd32(sp + 0x10u);
    args.r[3] = rd32(sp + 0x14u);
    args.r[0] = rd32(sp + 0x8u);

    /* Stack args: s0 = @(0,r15) = fifth local, s1 = @(4,r15) = sixth result. */
    args.s[0] = rd32(sp + 0x0u);
    args.s[1] = rd32(sp + 0x4u);

    (void)tc_call(0x8c01ff58u, &args);

    return 0;
}
