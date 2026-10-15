#include "tc_rt.h"

/* Fill the callee's stack arguments: the words at @(0..28,r15) of the caller's frame. */
static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

s32 fn_8c0424bc(s32 param_1, s32 param_2)
{
    /* r15 after sts.l PR,@-r15 and add #-0x14,r15: 0x8cffe000 - 4 - 0x14 */
    u32 sp = 0x8cffdfe8u;
    TcArgs args = { 0 };
    u32 r0;
    u32 r3;
    u32 r4;
    f32 fr0;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    wr32(sp, (u32)param_2);
    fr4 = rdf32((u32)param_1 + 0x20u);
    fr5 = rdf32((u32)param_1 + 0x14u);
    fr6 = rdf32((u32)param_1 + 0x08u);
    wrf32(sp + 0x10u, fr4);
    wrf32(sp + 0x0cu, fr5);
    wrf32(sp + 0x08u, fr6);

    /* jsr 0x8c0612e4 with r4 = sp + 8 */
    args.r[0] = sp + 0x08u;
    args.r[1] = sp + 0x08u;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    fill_stack_args(&args, sp);
    fr0 = tc_callf(0x8c0612e4u, &args);
    fr0 = sh4_fsqrt_rm(fr0);

    /* jsr 0x8c067fe0 with fr5 = fr0, fr4 = @(sp+12) */
    fr5 = fr0;
    fr4 = rdf32(sp + 0x0cu);
    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    fill_stack_args(&args, sp);
    fr0 = tc_callf(0x8c067fe0u, &args);

    /* fr3 = constant at 0x8c0425b4; ftrc result stored to @(4,sp) */
    fr3 = rdf32(0x8c0425b4u);
    fr0 = fr0 * fr3;
    r3 = (u32)sh4_ftrc(fr0);
    wr32(sp + 0x04u, r3);

    /* jsr 0x8c0612e4 with r4 = @sp (the param_2 value) */
    args.r[0] = rd32(sp);
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    fill_stack_args(&args, sp);
    fr0 = tc_callf(0x8c0612e4u, &args);
    fr0 = sh4_fsqrt_rm(fr0);

    /* jsr 0x8c067fe0 with fr5 = fr0, fr4 = @(param_2 + 4) */
    fr5 = fr0;
    fr4 = rdf32(rd32(sp) + 0x04u);
    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    fill_stack_args(&args, sp);
    fr0 = tc_callf(0x8c067fe0u, &args);

    /* second ftrc result in r4; r0 holds the first one from @(4,sp) */
    fr3 = rdf32(0x8c0425b4u);
    r0 = rd32(sp + 0x04u);
    fr0 = fr0 * fr3;
    r4 = (u32)sh4_ftrc(fr0);

    return (s32)(r0 - r4);
}
