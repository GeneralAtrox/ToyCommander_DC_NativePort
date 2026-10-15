#include "tc_rt.h"

/* Clears every field of a call block (integer args, fp args, stack words, rlo). */
static void zero_args(TcArgs *args)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        args->r[i] = 0;
        args->rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = 0;
    }
}

/* Stack words s0..s7 = @(0,r15)..@(28,r15) at the call; sp is r15 at the call. */
static void fill_stack(TcArgs *args, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

/* jsr to 0x8c07f17c with r4..r7 = a, b, c, d (no stack arguments pushed). r15 = 0x8cffdfec. */
static u32 call_f17c(u32 a, u32 b, u32 c, u32 d)
{
    TcArgs args;
    zero_args(&args);
    args.r[0] = a;
    args.r[1] = b;
    args.r[2] = c;
    args.r[3] = d;
    fill_stack(&args, 0x8cffdfecu);
    return tc_call(0x8c07f17cu, &args);
}

/* Pushes stack argument s0 (mov.l rN,@-r15 at r15 = 0x8cffdfec), then jsr to 0x8c07f4b8.
 * The delay-slot add #4,r15 pops it again after the call returns. */
static u32 call_f4b8(u32 a, u32 b, u32 c, u32 d, u32 s0)
{
    TcArgs args;
    zero_args(&args);
    wr32(0x8cffdfe8u, s0);
    args.r[0] = a;
    args.r[1] = b;
    args.r[2] = c;
    args.r[3] = d;
    fill_stack(&args, 0x8cffdfe8u);
    return tc_call(0x8c07f4b8u, &args);
}

u32 fn_8c07d788(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    /* Prologue: r13, r12, r11, r10 and PR are saved at 0x8cffdffc..0x8cffdfec.
     * Those saved values are the caller's registers (not visible here), so they are not modelled. */

    /* call 0x8c07f17c(param_1, param_3, param_4, param_4) */
    if (call_f17c(param_1, param_3, param_4, param_4) != 0) {
        return 1;
    }
    /* call 0x8c07f17c(param_2, param_3, param_4, param_4) */
    if (call_f17c(param_2, param_3, param_4, param_4) != 0) {
        return 1;
    }
    /* call 0x8c07f4b8(param_1, param_2, param_3, param_4, s0) with s0 = 0..5 in order */
    if (call_f4b8(param_1, param_2, param_3, param_4, 0u) != 0) {
        return 1;
    }
    if (call_f4b8(param_1, param_2, param_3, param_4, 1u) != 0) {
        return 1;
    }
    if (call_f4b8(param_1, param_2, param_3, param_4, 2u) != 0) {
        return 1;
    }
    if (call_f4b8(param_1, param_2, param_3, param_4, 3u) != 0) {
        return 1;
    }
    if (call_f4b8(param_1, param_2, param_3, param_4, 4u) != 0) {
        return 1;
    }
    if (call_f4b8(param_1, param_2, param_3, param_4, 5u) != 0) {
        return 1;
    }
    return 0;
}
