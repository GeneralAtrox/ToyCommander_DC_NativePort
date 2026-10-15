#include "tc_rt.h"

/* Reads the global at 0x8c0c78a0 (the value r13 points at in the original). */
static u32 read_g(void)
{
    return rd32(0x8c0c78a0u);
}

s32 fn_8c010e36(s32 param_1)
{
    /* r15 after the prologue: entry r15 is 0x8cffe000, minus 16 bytes of pushes and 4 bytes of frame */
    u32 sp = 0x8cffe000u - 20u;
    u32 g;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r5;
    u32 r6;
    u32 r8;
    u32 r12;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f }, { 0u } };

    r12 = (u32)param_1 * 2644u;
    wr32(sp, (u32)param_1);
    g = read_g();
    r8 = g + 260u;
    args.r[0] = r12;
    r0 = tc_call(0x8c04f0ccu, &args);
    wr32(r8, r0);
    g = read_g();
    r2 = rd32(g + 260u);
    if (r2 == 0u) {
        return 0;
    }
    wr32(g + 272u, rd32(sp));
    wr32(read_g() + 276u, 0u);
    wr32(read_g() + 264u, 0u);
    g = read_g();
    r1 = rd32(g + 260u);
    wr32(g + 268u, r1);
    r5 = read_g();
    r6 = read_g();
    r5 = rd32(r5 + 260u);
    r6 = rd32(r6 + 272u);
    if ((s32)r6 > 0) {
        do {
            r6 = r6 - 1u;
            wr32(r5 + 192u, 0u);
            wr32(r5 + 2640u, 0u);
            r5 = r5 + 2644u;
        } while ((s32)r6 > 0);
    }
    return (s32)r12;
}
