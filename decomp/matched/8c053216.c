#include "tc_rt.h"

static void load_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0u; i < 8u; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c053216(u32 param_s0)
{
    TcArgs args;
    u32 entry_sp;
    u32 s;
    u32 f;
    u32 p;
    u32 ret;

    (void)param_s0;

    entry_sp = 0x8cffe000u;
    s = entry_sp - 4u;
    f = s - 1000u;

    if (((s + 8u) & 3u) == 0u) {
        p = s + 8u;
    } else {
        p = s + 12u;
    }

    args.r[0] = f;
    args.r[1] = rd32(s + 4u);
    args.r[2] = p;
    args.r[3] = 0u;
    load_stack_args(&args, f);
    ret = tc_call(0x8c0683f0u, &args);

    if (ret != 0xffffffffu) {
        args.r[0] = rd32(0x8c0dfc74u);
        args.r[1] = f;
        args.r[2] = 0u;
        args.r[3] = 0u;
        load_stack_args(&args, f);
        (void)tc_call(0x8c0580b8u, &args);
    }
}
