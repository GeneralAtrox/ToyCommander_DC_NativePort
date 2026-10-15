#include "tc_rt.h"

/* Calls a guest function with r4..r7 and stack word s0 set, returns its r0. */
static u32 call_args(u32 target, u32 r4, u32 r5, u32 r6, u32 r7, u32 s0)
{
    TcArgs a = { { r4, r5, r6, r7 }, { 0 }, { s0 }, { 0 } };
    return tc_call(target, &a);
}

/* Smallest power of two (starting from 1) that is >= limit, as the original's shll loops compute it. */
static u32 pow2_at_least(s32 limit)
{
    u32 p = 1;
    if ((s32)p < limit) {
        do {
            p <<= 1;
        } while ((s32)p < limit);
    }
    return p;
}

s32 fn_8c04c4aa(u32 param_1)
{
    /* r15 is 0x8cffe000 at entry. The prologue pushes 7 words (r13..r8, PR) and then subtracts 0x44,
     * so the frame base is sp. The callee-saved spill slots above the frame are not modelled. */
    const u32 sp = 0x8cffe000u - 0x1c - 0x44;
    const u32 g_count = 0x8c0df1e8u;
    const u32 g_table = 0x8c0df1c4u;
    const u32 g_mode = 0x8c0a7788u;
    u32 r11;
    u32 r4;
    u32 v;
    u32 p;
    s32 ret;

    wr32(sp + 0xc, param_1);
    wr32(sp - 4, sp + 8);
    (void)call_args(0x8c06ddfeu, rd32(param_1 + 0x10), sp, sp + 0x10, sp + 4, sp + 8);

    /* Loop 1: release every non-null handle in the table, then clear the count. */
    wr32(sp, 0);
    while ((s32)rd32(sp) < (s32)rd32(g_count)) {
        r11 = rd32(g_table + (rd32(sp) << 2));
        if (r11 != 0) {
            if (rd32(g_mode) == 2) {
                (void)call_args(0x8c058d26u, r11, 0, 0, 0, 0);
            }
            (void)call_args(0x8c04f102u, r11, 0, 0, 0, 0);
        }
        wr32(g_table + (rd32(sp) << 2), 0);
        wr32(sp, rd32(sp) + 1);
    }
    wr32(g_count, 0);

    /* Loop 2: fill the table with up to 4 new handles. */
    while ((s32)rd32(g_count) < 4) {
        (void)call_args(0x8c04eed8u, sp + 0x20, 0x24, 0, 0, 0);
        wr32(sp + 0x3c, 0x903);
        wr32(sp + 0x18, 0);
        wr32(sp + 0x1c, rd32(sp + 8));
        wr32(sp + 0x14, rd32(sp + 4));
        wr32(sp + 0xc, sp + 0x20);
        r11 = call_args(0x8c04f0ccu, 0x3c, 0, 0, 0, 0);
        r4 = r11;
        if (r11 != 0) {
            (void)call_args(0x8c04eed8u, r11, 0x3c, 0, 0, 0);
            r4 = 0;
            if (rd32(g_mode) == 2) {
                v = rd32(sp + 0x18);
                wr32(sp - 4, v);
                r4 = call_args(0x8c058cbeu, r11, rd32(sp + 0xc), rd32(sp + 0x14), rd32(sp + 0x1c), v);
            }
            if (r4 == 0) {
                (void)call_args(0x8c04f102u, r11, 0, 0, 0, 0);
            } else {
                r4 = r11;
            }
        }
        wr32(g_table + (rd32(g_count) << 2), r4);
        if (r4 == 0) {
            break;
        }
        wr32(g_count, rd32(g_count) + 1);
    }

    if (rd32(g_table) == 0) {
        ret = (s32)0xfffff842u;
    } else {
        p = pow2_at_least((s32)rd32(sp + 4));
        wrf32(0x8c0df1ecu, (f32)(s32)rd32(sp + 4) / (f32)(s32)p);
        p = pow2_at_least((s32)rd32(sp + 8));
        wrf32(0x8c0df1f0u, (f32)(s32)rd32(sp + 8) / (f32)(s32)p);
        wr32(0x8c0df1e4u, 0);
        wr32(0x8c0df1d4u, rd32(0x8c0fcec4u));
        ret = 0;
    }
    return ret;
}
