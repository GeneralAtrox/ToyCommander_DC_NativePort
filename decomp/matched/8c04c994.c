#include "tc_rt.h"

/* Stack arguments of a call made with r15 = sp: the words at @(0,r15)..@(28,r15). */
static void set_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

u32 fn_8c04c994(u32 param_1, u32 param_2)
{
    /* r15 after the frame allocation (entry r15 - 8 pushes - 0x208). Entry r15 is not an input;
     * 0x8cffe000 is the guest stack top the original was run with, as seen in the dev check. */
    u32 s = 0x8cffe000u - 0x210u;
    TcArgs args = {0};
    u32 v;

    wr32(s, param_2);
    wr32(s - 4, 0);

    args.r[0] = param_1;
    args.r[1] = s + 0x204;
    args.r[2] = s + 0x104;
    args.r[3] = s + 4;
    set_stack_args(&args, s - 4);
    (void)tc_call(0x8c04cc28u, &args);

    v = rd32(s);
    wr32(s - 8, v);

    args.r[0] = param_1;
    args.r[1] = s + 0x204;
    args.r[2] = s + 0x104;
    args.r[3] = s + 4;
    set_stack_args(&args, s - 8);
    (void)tc_call(0x8c04ce18u, &args);

    return param_1;
}
