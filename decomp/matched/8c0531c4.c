#include "tc_rt.h"

/* The callee's stack arguments: the words at @(0,r15)..@(28,r15) at the call. */
static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0u; i < 8u; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c0531c4(u32 param_s0, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};
    u32 sp;
    u32 p;
    u32 ret;

    /* sts.l PR,@-r15 then add r0,r15 with r0 = -1008: frame base. */
    sp = 0x8cffe000u - 4u - 1008u;

    /* fmov.s fr4,@r15 ; fmov fr5,@(r0,r15) with r0 = 4 */
    wrf32(sp, param_fr4);
    wrf32(sp + 4u, param_fr5);

    /* tst r0,r5 with r0 = sp+1016, r5 = 3: pick the aligned or unaligned pointer. */
    if (((sp + 1016u) & 3u) == 0u) {
        p = sp + 1016u;
    } else {
        p = sp + 1020u;
    }

    /* r4 = sp+8 (delay slot), r5 = [sp+1012] = param_s0 (entry @(0,r15)), r6 = p */
    args.r[0] = sp + 8u;
    args.r[1] = param_s0;
    args.r[2] = p;
    fill_stack_args(&args, sp);
    ret = tc_call(0x8c0683f0u, &args);

    if (ret != 0xffffffffu) {
        /* fmov.s @(r0,r15),fr5 with r0 = 4 ; fmov.s @r15,fr4 ; r4 = sp+8 */
        args.fr[1] = rdf32(sp + 4u);
        args.fr[0] = rdf32(sp);
        args.r[0] = sp + 8u;
        fill_stack_args(&args, sp);
        (void)tc_callf(0x8c055e9au, &args);
    }
}
