#include "tc_rt.h"

static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        args->s[k] = rd32(sp + 4u * k);
    }
}

s32 fn_8c05881e(s32 param_1, u32 param_2, s32 param_3)
{
    /* r15 after the prologue (saved r13..r10, PR, then add #-0x28) */
    u32 sp = 0x8cffe000u - 0x3cu;
    u32 p1 = (u32)param_1;
    f32 f_2c;
    f32 f_28;
    f32 prod;
    TcArgs args = {0};
    u32 r11;
    u32 r10;
    u32 r7;
    u32 r13;
    s32 p3;

    wr32(sp, param_2);
    wr32(sp + 4u, (u32)param_3);

    f_2c = rdf32(p1 + 0x2cu);
    f_28 = rdf32(p1 + 0x28u);
    prod = f_28 * f_2c;
    args.r[0] = (u32)sh4_ftrc(prod) << 1;
    args.r[1] = param_2;
    args.r[2] = (u32)param_3;
    fill_stack_args(&args, sp);
    r11 = tc_call(0x8c04f0ccu, &args);

    if (r11 == 0) {
        wr32(0x8c0dfb50u, 1u);
        wr32(sp - 4u, 0x8c0a0950u);
        wr32(sp - 8u, 0x8c0a0954u);
        args.r[0] = 0x8c0dfb54u;
        args.r[1] = param_2;
        args.r[2] = (u32)param_3;
        fill_stack_args(&args, sp - 8u);
        tc_call(0x8c06829cu, &args);
        return 0;
    }

    p3 = (s32)rd32(sp + 4u);
    r13 = sp + 8u;
    if (p3 == 0) {
        wr32(r13 + 0x1cu, 0u);
        wr32(r13 + 0x10u, 0xf800u);
        wr32(r13 + 0x14u, 0x7e0u);
        wr32(r13 + 0x18u, 0x1fu);
    } else if (p3 == 1) {
        wr32(r13 + 0x1cu, 0x8000u);
        wr32(r13 + 0x10u, 0x7c00u);
        wr32(r13 + 0x14u, 0x3e0u);
        wr32(r13 + 0x18u, 0x1fu);
    } else {
        wr32(r13 + 0x1cu, 0xf000u);
        wr32(r13 + 0x10u, 0xf00u);
        wr32(r13 + 0x14u, 0xf000u >> 8);
        wr32(r13 + 0x18u, 0xfu);
    }

    r10 = (u32)sh4_ftrc(rdf32(p1 + 0x28u));
    wr32(sp - 4u, r10);
    wr32(sp - 8u, param_2);
    wr32(sp - 12u, rd32(r13 + 0x1cu));
    wr32(sp - 16u, rd32(r13 + 0x18u));
    wr32(sp - 20u, rd32(r13 + 0x14u));
    wr32(sp - 24u, rd32(r13 + 0x10u));
    wr32(sp - 28u, 0x10u);

    r7 = (u32)sh4_ftrc(rdf32(p1 + 0x2cu));
    args.r[0] = r11;
    args.r[1] = r10 << 1;
    args.r[2] = r10;
    args.r[3] = r7;
    fill_stack_args(&args, sp - 28u);
    tc_call(0x8c073168u, &args);
    return (s32)r11;
}
