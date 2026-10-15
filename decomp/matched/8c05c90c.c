#include "tc_rt.h"

/* Copies the 8 words at sp..sp+28 (the callee's stack arguments) into args->s. */
static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

u32 fn_8c05c90c(u32 param_1, u32 param_2)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };

    /* mov.l r5,@r15 with r15 = 0x8cffdff4 (0x8cffe000 - 12) */
    wr32(0x8cffdff4, param_2);

    if (param_1 != 0 && rd8(param_1) != 0) {
        args.r[0] = 0x8c0a7c10;
        args.r[1] = param_1;
        args.r[2] = param_2;
        /* tail call: r15 is back at the caller's 0x8cffe000 */
        fill_stack_args(&args, 0x8cffe000);
        return tc_call(0x8c06e9b0, &args);
    }

    wr32(0x8c0dfb50, 3);
    /* pushes: "ObjectLoadMalloc()" at @(4,r15), format string at @(0,r15); r15 = 0x8cffdfec */
    wr32(0x8cffdff0, 0x8c0a0a38);
    wr32(0x8cffdfec, 0x8c0a0a1c);
    args.r[0] = 0x8c0dfb54;
    args.r[1] = param_2;
    fill_stack_args(&args, 0x8cffdfec);
    (void)tc_call(0x8c06829c, &args);
    return 0;
}
