#include "tc_rt.h"

/* Builds the argument block for a call: r4..r6 = a0..a2, fr4 = param_1 (the original never
 * changes fr4), s[] = the words at sp+0..sp+28 as the original's @(0,r15)..@(28,r15). */
static void fill_args(TcArgs *args, u32 sp, f32 fr4, u32 a0, u32 a1, u32 a2)
{
    u32 i;

    args->r[0] = a0;
    args->r[1] = a1;
    args->r[2] = a2;
    args->r[3] = 0;
    args->fr[0] = fr4;
    for (i = 1; i < 8; i++) {
        args->fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

static u32 call_u32(u32 target, u32 sp, f32 fr4, u32 a0, u32 a1, u32 a2)
{
    TcArgs args;

    fill_args(&args, sp, fr4, a0, a1, a2);
    return tc_call(target, &args);
}

static f32 call_f32(u32 target, u32 sp, f32 fr4, u32 a0)
{
    TcArgs args;

    fill_args(&args, sp, fr4, a0, 0, 0);
    return tc_callf(target, &args);
}

u32 fn_8c020276(f32 param_1, s32 param_2, f32 param_3)
{
    /* r15 is 0x8cffe000 at entry; the prologue pushes 7 words and then does add #-0x18,r15. */
    u32 sp = 0x8cffe000u - 52u;
    u32 r4 = (u32)param_2;
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10 = 0;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 g2;
    u32 cur;
    f32 sq;
    f32 f0;

    /* Prologue pushes of r13..r8 and PR. Their caller values are not inputs, so they are stored as 0. */
    wr32(sp + 48u, 0);
    wr32(sp + 44u, 0);
    wr32(sp + 40u, 0);
    wr32(sp + 36u, 0);
    wr32(sp + 32u, 0);
    wr32(sp + 28u, 0);
    wr32(sp + 24u, 0);
    /* mov.l r5,@(4,r15): param_3 bits are in r5. */
    wrf32(sp + 4u, param_3);

    if (r4 == 0) {
        return 0;
    }

    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    g2 = rd32(0x8c0c78a0u);
    r4 = rd32(rd32(g2 + 456u) + ((r4 - 1u) << 2));
    if ((s32)rd32(rd32(r4 + 256u)) < 2) {
        return 0;
    }

    sq = param_1 * param_1;
    r12 = rd32(r4 + 264u);
    wrf32(sp + 8u, sq);
    r9 = 1;
    r13 = rd32(g2 + 540u);

    while (r13 != 0) {
        r8 = rd32(r13 + 268u);
        if ((rd32(r13 + 100u) & 0x82u) == 0) {
            cur = rd32(r13 + 264u);
            r5 = rd32(cur + 276u);
            if ((r5 & r9) != 0 && (r5 & 6u) == 0) {
                r11 = cur + 0x24u;
                call_u32(0x8c01ea0cu, sp, param_1, sp + 12u, r12 + 0x24u, r11);
                f0 = call_f32(0x8c0612e4u, sp, param_1, sp + 12u);
                wrf32(sp, f0);
                if (rdf32(sp + 8u) > f0) {
                    if (call_u32(0x8c0423b4u, sp, param_1, r12, r11, rd32(sp + 4u)) != 0) {
                        wrf32(sp + 8u, rdf32(sp));
                        r10 = rd32(r13 + 132u);
                    }
                }
            }
        }
        r13 = rd32(r8 + 288u);
    }

    return r10;
}
