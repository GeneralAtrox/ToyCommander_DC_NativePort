#include "tc_rt.h"

/* Copies the callee stack words @(0..28,r15) from the frame at sp. */
static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

/* One call with r4 and r5 set; the other argument registers are not compared. */
static u32 call_r4_r5(u32 target, u32 r4, u32 r5, u32 sp)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.r[1] = r5;
    fill_stack_args(&args, sp);
    return tc_call(target, &args);
}

u32 fn_8c05d386(s32 param_1, s32 param_2)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdff4u; /* r15 after the prologue: 0x8cffe000 - 12 */
    u32 r13 = (u32)param_1;
    u32 b;
    u32 ptr;
    u32 r0;

    wr32(sp + 8, sh4_r(13));
    wr32(sp, (u32)param_2);

    b = (u32)(s32)(s8)rd8(r13 + 0x30);
    if ((b & 0x2) == 0) {
        return 0;
    }

    args.r[0] = (u32)param_1;
    args.r[1] = (u32)param_2;
    args.rlo[0] = b;
    args.rlo[1] = 0x1c02u;
    args.rlo[2] = r13 + 0x30;
    args.rlo[3] = 0x8c081b40u;
    fill_stack_args(&args, sp);
    r0 = tc_call(0x8c081b40u, &args);
    if (r0 == 0) {
        return 0;
    }

    ptr = rd32(r13 + 0x34);
    if (ptr == 0) {
        return 0;
    }

    if ((rd8(ptr + 2) & 0x1) != 0) {
        r0 = call_r4_r5(0x8c05d110u, r13, (u32)param_2, sp);
    } else {
        r0 = call_r4_r5(0x8c05d2c8u, r13, (u32)param_2, sp);
    }
    if (r0 == 0) {
        wr8(r13 + 0x30, (u8)((rd8(r13 + 0x30) & 0xf3) | 0x4));
    }

    call_r4_r5(0x8c05ce7c, r13, (((u32)param_2) << 2) | 1u, sp);
    return 1;
}
