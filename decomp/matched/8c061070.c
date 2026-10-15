#include "tc_rt.h"

/* Bit-exact reinterpretation of a 32-bit word as a single-precision float (fr register contents). */
static f32 bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } v;

    v.u = bits;
    return v.f;
}

static u32 f32_to_bits(f32 value)
{
    union {
        u32 u;
        f32 f;
    } v;

    v.f = value;
    return v.u;
}

void fn_8c061070(f32 param_1, u32 param_2, u32 param_3, s32 param_4, u32 param_5, u32 param_6, s32 param_7, s32 param_8, s32 param_9)
{
    u32 base = (u32)param_4;
    TcArgs args = {0};
    f32 result;
    f32 scaled;
    f32 quotient;

    wr32(base + 0x4, param_5);
    wr32(base + 0x8, param_6);
    wr32(base + 0xc, (u32)param_7);
    wr32(base + 0x10, (u32)param_8);

    /* jsr @r3 with r4 = param_9 >> 1 (arithmetic). r5..r7 still hold the entry values. */
    args.r[0] = (u32)(param_9 >> 1);
    args.r[1] = param_5;
    args.r[2] = param_6;
    args.r[3] = (u32)param_7;
    args.fr[0] = param_1;
    args.fr[1] = bits_to_f32(param_2);
    args.fr[2] = bits_to_f32(param_3);
    /* Stack words at the call: @(0,r15)..@(28,r15). s[4] and s[5] hold the saved PR and r13,
       which are not inputs to this function, so they are left at zero. */
    args.s[0] = (u32)param_7;
    args.s[1] = param_3;
    args.s[2] = param_2;
    args.s[3] = f32_to_bits(param_1);
    args.s[6] = (u32)param_8;
    args.s[7] = (u32)param_9;
    result = tc_callf(0x8c0611d0, &args);

    /* fldi1 / fadd: fr3 = 2.0f, then fmul fr3,fr0. */
    scaled = result * 2.0f;
    wrf32(base + 0x20, scaled);

    /* fr1 = scaled * param_1 * (float)param_7 / (float)param_8, in the original order. */
    quotient = ((scaled * param_1) * (f32)param_7) / (f32)param_8;
    wrf32(base + 0x1c, quotient);

    wr32(base + 0x24, param_2);
    wr32(base + 0x28, param_3);
}
