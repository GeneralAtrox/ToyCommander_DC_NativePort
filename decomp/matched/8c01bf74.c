#include "tc_rt.h"

/* Stack words at @(0,r15)..@(28,r15): the callee's stack arguments at the call. */
static void set_stack_args(TcArgs *args, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

f32 fn_8c01bf74(u32 param_r4)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdff4; /* 0x8cffe000 - 4 (sts.l PR) - 8 (add #-8) */
    u32 r4_reload;
    f32 r1;
    f32 r2;
    f32 r1_reload;

    wr32(sp, param_r4);
    args.r[0] = param_r4;
    set_stack_args(&args, sp);
    r1 = tc_callf(0x8c01c0e8, &args);

    wrf32(sp + 4, r1);
    r4_reload = rd32(sp);
    args.r[0] = r4_reload;
    set_stack_args(&args, sp);
    r2 = tc_callf(0x8c01c0e8, &args);

    r1_reload = rdf32(sp + 4);
    return r1_reload * r2;
}
