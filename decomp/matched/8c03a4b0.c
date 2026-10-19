#include "tc_rt.h"

/* fabs of one single-precision value, used only in the comparisons below. */
static f32 fabs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* Argument block for a call that takes r4..r7 and no float arguments. */
static TcArgs args_r4567(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = { { r4, r5, r6, r7 }, { 0.0f }, { 0u }, { 0u } };
    return args;
}

/* Stack arguments of a call made with r15 = sp: s[k] is the word at @(4k,r15) at the call. */
static void set_stack_args(TcArgs *args, u32 sp)
{
    args->s[0] = rd32(sp);
    args->s[1] = rd32(sp + 4u);
    args->s[2] = rd32(sp + 8u);
    args->s[3] = rd32(sp + 12u);
    args->s[4] = rd32(sp + 16u);
    args->s[5] = rd32(sp + 20u);
    args->s[6] = rd32(sp + 24u);
    args->s[7] = rd32(sp + 28u);
}

void fn_8c03a4b0(s32 param_1)
{
    /* r15 is 0x8cffe000 at entry. After the prologue (6 saved registers, PR, 0x2c of locals)
     * the frame base is b. The saved register words are not written here: they hold caller values. */
    u32 b = 0x8cffe000u - 0x48u;
    u32 r4 = (u32)param_1;
    u32 r5 = rd32(r4 + 0x10cu);
    u32 r6 = rd32(r5 + 0x20cu);
    u32 r7, r9, r10, r11, r12, r1, r3, iv, ivm, w, idx, ret;
    s32 v;
    f32 c;
    int skip;
    TcArgs args;

    if (r6 == 0u) {
        return;
    }
    if (rd32(r6 + 0x40u) == 0u) {
        return;
    }
    if ((rd32(r4 + 0x64u) & 0x2000u) == 0u) {
        return;
    }
    r10 = rd32(r4 + 0x108u);
    iv = rd32(r10 + 0x38u);
    wr32(b + 4u, iv);
    r7 = rd32(r5 + 0x210u);
    r3 = rd32(0x8c0a5ac4u);
    r11 = rd32(r6 + 0x44u);
    r12 = rd32(r7 + 0x14u);
    r7 = 1u;

    if (r3 != 0u) {
        v = (s32)rd32(r5 + 0x124u);
        if (v >= 0 && v <= 3) {
            r4 = (u32)v + 1u;
        } else {
            r4 = 1u;
        }
    } else if ((rd32(r4 + 0x64u) & 1u) != 0u) {
        r4 = 0u;
    } else {
        v = (s32)rd32(r5 + 0x128u);
        if (v <= 0 || v > 12) {
            return;
        }
        /* SH-4 at 8c03a53c: r0 = 3, r1 = r4 = v - 1, r2 = callee address, r3 = 0. */
        args = args_r4567((u32)v - 1u, r5, r6, r7);
        args.rlo[0] = 3u;
        args.rlo[1] = (u32)v - 1u;
        args.rlo[2] = 0x8c067c64u;
        args.rlo[3] = 0u;
        set_stack_args(&args, b);
        r4 = tc_call(0x8c067c64u, &args) + 1u;
    }

    w = rd32(r5 + 0x214u);
    wr32(b + 0x10u, w);
    r5 = rd32(r6 + 0x40u);
    r9 = ((s32)r5 > 2) ? 1u : 4u;
    idx = r4 << 2;
    wr32(b, r5);
    wr32(b + 0xcu, idx);

    while ((s32)rd32(b) > 0) {
        r1 = rd32(r11 + 8u + rd32(b + 0xcu));
        wr32(b + 8u, r1);
        if ((s32)r1 > 0) {
            if ((rd32(b + 0x10u) & r9) == 0u) {
                skip = 1;
            } else {
                ivm = rd32(b + 4u);
                c = rdf32(0x8c03a5c8u);
                skip = (c > fabs_f32(rdf32(ivm + 0x146cu)) && c > fabs_f32(rdf32(ivm + 0x1470u)));
            }
            if (skip) {
                wr32(r12, 0u);
            } else {
                r6 = rd32(r11);
                args = args_r4567(b + 0x20u, r10, r6, r7);
                set_stack_args(&args, b);
                tc_call(0x8c011498u, &args);
                r6 = rd32(r11 + 4u);
                args = args_r4567(b + 0x14u, r10, r6, r7);
                set_stack_args(&args, b);
                tc_call(0x8c011498u, &args);
                if (rd32(r12) != 0u) {
                    args = args_r4567(rd32(r12), b + 0x20u, b + 0x14u, r7);
                    set_stack_args(&args, b);
                    tc_call(0x8c064be2u, &args);
                } else {
                    wr32(b - 4u, 0u);
                    wr32(b - 8u, 0u);
                    wr32(b - 12u, b + 0x14u);
                    wr32(b - 16u, b + 0x20u);
                    args = args_r4567(rd32(b + 8u), r10, r6, b + 0x20u);
                    set_stack_args(&args, b - 16u);
                    ret = tc_call(0x8c040f5au, &args);
                    args = args_r4567(ret, 0u, r10, b + 0x20u);
                    set_stack_args(&args, b - 12u);
                    ret = tc_call(0x8c065df6u, &args);
                    wr32(r12, ret);
                }
            }
        }
        r11 += 0x1cu;
        r9 <<= 1;
        wr32(b, rd32(b) - 1u);
        r12 += 4u;
    }
}
