#include "tc_rt.h"

static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

u32 fn_8c0506be(u32 param_1)
{
    TcArgs args;
    u32 sp;
    u32 uVar1;

    /* r15 = 0x8cffe000 - 12 after the three pushes; param_1 is saved at @r15 */
    sp = 0x8cffe000u - 12;
    wr32(sp, param_1);

    /* uVar1 = fn_8c04f0cc(0xc) */
    args.r[0] = 0xc;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    fill_stack_args(&args, sp);
    uVar1 = tc_call(0x8c04f0cc, &args);

    /* fn_8c04eed8(uVar1, 0xc) */
    args.r[0] = uVar1;
    args.r[1] = 0xc;
    args.r[2] = 0;
    args.r[3] = 0;
    fill_stack_args(&args, sp);
    tc_call(0x8c04eed8, &args);

    /* fn_8c0502c4(param_1, 0x8c050634, uVar1) */
    args.r[0] = param_1;
    args.r[1] = 0x8c050634u;
    args.r[2] = uVar1;
    args.r[3] = 0;
    fill_stack_args(&args, sp);
    tc_call(0x8c0502c4, &args);

    return uVar1;
}
