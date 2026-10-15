#include "tc_rt.h"

/* Loads the callee argument registers r4-r6 from the frame at sp (mov.l @r15 / @(4,r15) / @(8,r15)),
   and fills the stack words s0..s7 = @(0,r15)..@(28,r15) as the TcArgs comment requires. */
static void load_call_args(TcArgs *args, u32 sp)
{
    u32 i;

    args->r[0] = rd32(sp);
    args->r[1] = rd32(sp + 4u);
    args->r[2] = rd32(sp + 8u);
    args->r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(sp + 4u * i);
    }
}

u32 fn_8c05f076(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args;
    u32 sp;
    u32 r0;

    /* sts.l PR,@-r15 is not modelled (PR is not an input here); the frame starts at sp = 0x8cffe000 - 0x10 */
    sp = 0x8cffdff0u;
    /* add #-0xc,r15; mov.l r4,@r15; mov.l r5,@(0x4,r15); mov.l r6,@(0x8,r15) */
    wr32(sp, param_1);
    wr32(sp + 4u, param_2);
    wr32(sp + 8u, param_3);

    /* bsr 0x8c05ed5c with r4 = param_1, r5 = param_2, r6 = param_3 */
    load_call_args(&args, sp);
    r0 = tc_call(0x8c05ed5cu, &args);
    if (r0 == 0u) {
        return 0u;
    }

    /* jsr @r3 (0x8c05b270) with r4 = param_1, r5 = param_2, r6 = param_3 */
    load_call_args(&args, sp);
    (void)tc_call(0x8c05b270u, &args);
    return 1u;
}
