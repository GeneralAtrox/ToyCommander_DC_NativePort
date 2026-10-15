#include "tc_rt.h"

static void set_stack_args(TcArgs *args, u32 sp)
{
    u32 i;
    for (i = 0u; i < 8u; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c049820(void)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f } };
    u32 r13 = 0x8c0d5904u;
    u32 r12 = 0x63u;
    u32 r15 = 0x8cffe000u - 20u;
    s32 r11 = 4;

    do {
        r15 -= 4u;
        wr32(r15, r12);
        set_stack_args(&args, r15);
        args.r[0] = rd32(r13 + 532u);
        args.r[1] = 0u;
        args.r[2] = 0u;
        args.r[3] = 0u;
        (void)tc_call(0x8c066cb8u, &args);
        r13 += 620u;

        r15 -= 4u;
        wr32(r15, r12);
        set_stack_args(&args, r15);
        args.r[0] = rd32(r13 + 532u);
        (void)tc_call(0x8c066cb8u, &args);
        r13 += 620u;

        r15 += 8u;
        r11 -= 2;
    } while (r11 > 0);
}
