#include "tc_rt.h"

/* Clears the argument registers and fills the stack words the callee would see at @(0,r15)..@(28,r15).
 * At every call site r15 is 0x8cffdff0 (the frame base after the prologue). */
static void init_args(TcArgs *args)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        args->r[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(0x8cffdff0u + 4u * i);
    }
}

void fn_8c01f5d8(s32 param_2, s32 param_3)
{
    TcArgs args;
    s32 half;
    f32 fr0;
    u32 r4;
    u32 r13;
    u32 saved;

    /* sts/mov to the frame: [r15] = r5 sits in the bt/s delay slot, so it always runs. */
    wr32(0x8cffdff0u, (u32)param_3);
    if (param_2 == 0) {
        return;
    }

    r4 = (u32)param_2;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }

    /* r13 = ((r4 - 1) << 2) indexed into the table at [[0x8c0c78a0] + 456]. */
    r13 = (r4 - 1u) << 2;
    r13 = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + r13);
    if (rd32(rd32(r13 + 256u)) != 3u) {
        return;
    }

    saved = rd32(r13 + 264u);
    wr32(0x8cffdff4u, saved);

    /* addc with T = (0 > r5): r4 = r5 + (r5 < 0), then shar 1 in the jsr delay slot. */
    half = param_3 + (param_3 < 0);
    init_args(&args);
    args.r[0] = (u32)(half >> 1);
    fr0 = tc_callf(0x8c0611d0u, &args);

    init_args(&args);
    args.r[0] = saved;
    args.fr[0] = fr0;
    tc_call(0x8c053e70u, &args);

    init_args(&args);
    args.r[0] = r13 + 164u;
    tc_call(0x8c0446e4u, &args);

    wr32(r13 + 100u, rd32(r13 + 100u) | 1024u);
}
