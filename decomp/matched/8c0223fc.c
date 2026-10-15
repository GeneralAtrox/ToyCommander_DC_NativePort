#include "tc_rt.h"

/* Copies the eight words at @(0,r15)..@(28,r15) of the caller's frame into args.s. */
static void set_stack_args(TcArgs *args, u32 sp_at_call)
{
    u32 i;

    for (i = 0; i < 8u; i++) {
        args->s[i] = rd32(sp_at_call + (i << 2));
    }
}

void fn_8c0223fc(s32 param_1, s32 param_2, s32 param_3, u32 param_4)
{
    /* Guest stack frame base: r15 after "add #-0x28,r15". */
    u32 sp = 0x8cffdfc0u;
    u32 r11 = (u32)param_3;
    u32 r10;
    u32 r12;
    u32 base;
    u32 x;
    u32 u;
    u32 v;
    u32 c;
    TcArgs args;

    if (param_1 == 0) {
        return;
    }

    base = rd32(0x8c0c78a0u);
    x = rd32(base + 0x1c8u);
    r12 = rd32(x + ((rd32(0x8c0a72bcu) - 1u) << 2));
    if ((rd32(r12 + 0x64u) & 2u) != 0) {
        return;
    }

    r10 = rd32((u32)param_1 + 4u);
    if (!((s32)r11 >= 1 && (s32)r11 <= 3)) {
        r10 = 0;
        r11 = 1;
    }
    if (param_2 == 0) {
        return;
    }

    u = rd32(base + 0x18cu);
    wr32(sp + 0u, (u32)param_2);
    wr32(sp + 4u, u);
    v = rd32(u + (((u32)param_2 - 1u) << 2));
    wr32(sp + 8u, v);
    wr32(sp + 0x24u, v);
    wr32(sp + 0x1cu, r11);
    wr32(sp + 0x20u, 1u);

    args.r[0] = v;
    args.r[1] = (u32)param_2;
    args.r[2] = base;
    args.r[3] = param_4;
    set_stack_args(&args, sp);
    c = tc_call(0x8c0393dcu, &args);

    if (c == 1u) {
        args.r[0] = r12;
        args.r[1] = param_4;
        args.r[2] = sp + 0xcu;
        args.r[3] = param_4;
        set_stack_args(&args, sp);
        tc_call(0x8c018860u, &args);
    } else {
        wr32(sp - 4u, 1u);
        args.r[0] = r12;
        args.r[1] = param_4;
        args.r[2] = sp + 0xcu;
        args.r[3] = (r10 != 0 && (s32)r11 > 1) ? r10 : 0;
        set_stack_args(&args, sp - 4u);
        tc_call(0x8c016980u, &args);
    }
}
