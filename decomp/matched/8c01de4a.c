#include "tc_rt.h"

static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

u32 fn_8c01de4a(u32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u - 8u;
    u32 first;
    u32 second;

    /* sts.l PR,@-r15 (at 0x8cffdffc) is not reproduced: PR is not visible to this code. */
    wr32(sp, param_1);

    args.r[0] = param_1;
    fill_stack_args(&args, sp);
    first = tc_call(0x8c01ca2cu, &args);
    wr32(sp + 4, first);

    args.r[0] = rd32(sp);
    fill_stack_args(&args, sp);
    second = tc_call(0x8c01ca2cu, &args);

    args.r[0] = rd32(sp + 4);
    args.r[1] = second;
    fill_stack_args(&args, sp);
    (void)tc_call(0x8c019e60u, &args);

    return 0;
}
