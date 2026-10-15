#include "tc_rt.h"

/* Stack arguments of the next call: s[i] = the word at @(4i,r15), with r15 = sp at the call. */
static void load_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8u; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

f32 fn_8c05dda2(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7)
{
    /* r15 is not an input: the stack frame base is modelled at this guest address. */
    u32 sp = 0x8cffdfe4u;
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 status;

    /* sts.l PR,@-r15 is not modelled (PR is not an input). add #-0x18,r15 */
    wr32(sp + 0x14u, param_r4);
    wr32(sp + 0x10u, param_r5);
    wr32(sp + 0xcu, param_r6);
    wr32(sp + 0x8u, param_r7);

    /* bsr 0x8c05d524 with fr4 = global, r4 = saved r4 */
    args.fr[0] = rdf32(0x8c0a0ee4u);
    args.r[0] = rd32(sp + 0x14u);
    load_stack_args(&args, sp);
    (void)tc_call(0x8c05d524u, &args);

    /* mov r15,r3 ; mov.l r3,@-r15 : push the frame base */
    wr32(sp - 4u, sp);
    sp = sp - 4u;
    args.r[2] = rd32(sp + 0xcu);
    args.r[3] = sp + 0x8u;
    args.r[1] = rd32(sp + 0x10u);
    args.r[0] = rd32(sp + 0x14u);
    load_stack_args(&args, sp);
    status = tc_call(0x8c05dc42u, &args);

    /* delay slot of bf/s: add #0x4,r15 runs on both paths */
    sp = sp + 0x4u;

    if (status == 0u) {
        return rdf32(0x8c0a0ee4u);
    }

    args.r[2] = rd32(sp + 0xcu);
    args.r[1] = rd32(sp + 0x10u);
    args.fr[1] = rdf32(sp);
    args.fr[0] = rdf32(sp + 0x4u);
    args.r[0] = rd32(sp + 0x14u);
    load_stack_args(&args, sp);
    return tc_callf(0x8c05dcc0u, &args);
}
