#include "tc_rt.h"

static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c059440(s32 param_2)
{
    u32 r13 = (u32)param_2;
    u32 r12;
    u32 r11;
    u32 sp = 0x8cffe000u - 20u;
    TcArgs args;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    args.r[0] = rd32(r13 + 0x550u);
    args.r[1] = 0x70000008u;
    args.r[2] = 0x800u;
    args.r[3] = 0u;
    fill_stack_args(&args, sp);
    r12 = tc_call(0x8c0770b8u, &args);

    args.r[0] = rd32(r13 + 0x550u);
    args.r[1] = 0x70000009u;
    args.r[2] = 0x1000u;
    args.r[3] = 0u;
    fill_stack_args(&args, sp);
    r11 = tc_call(0x8c0770b8u, &args);

    if (r12 != 0u && r11 != 0u) {
        wr32(sp - 4u, sp);
        args.r[0] = r12;
        args.r[1] = sp;
        args.r[2] = sp;
        args.r[3] = r13 + 0x588u;
        fill_stack_args(&args, sp - 4u);
        tc_call(0x8c079768u, &args);

        wr32(sp - 8u, r13 + 0x594u);
        args.r[0] = r11;
        args.r[1] = r13 + 0x590u;
        args.r[2] = r13 + 0x58cu;
        args.r[3] = sp;
        fill_stack_args(&args, sp - 8u);
        tc_call(0x8c079768u, &args);

        fr4 = 1.0f;
        fr4 = fr4 + fr4;
        fr3 = rdf32(r13 + 0x588u);
        fr3 = fr3 - fr4;
        wrf32(r13 + 0x588u, fr3);
        fr2 = rdf32(r13 + 0x590u);
        fr2 = fr2 + fr4;
        wrf32(r13 + 0x590u, fr2);
    }
}
