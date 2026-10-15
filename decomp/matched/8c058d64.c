#include "tc_rt.h"

void fn_8c058d64(s32 param_1)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 p = (u32)param_1;
    u32 sp = 0x8cffe000u - 16u; /* r15 after the saved r13/PR and the 8-byte reserve */
    s32 v;
    s32 w;
    u32 t;

    /* The saved r13 and PR slots (@E0-4, @E0-8) are not written: the caller's values are not available. */

    /* bsr 0x8c059c90(p, 0, 1, [p+0x24], [p+0x28]-3) */
    sp -= 4u;
    t = rd32(p + 0x28) - 3u;
    wr32(sp, t);
    args.r[0] = p;
    args.r[1] = 0u;
    args.r[2] = 1u;
    args.r[3] = rd32(p + 0x24);
    args.s[0] = t;
    (void)tc_call(0x8c059c90u, &args);

    /* jsr 0x8c07cc22(p, 2, 0, [p+0x28]-2, s0 = (v + (v<0)) >> 1, s1 = 2) */
    sp -= 4u;
    wr32(sp, 2u);
    v = (s32)rd32(p + 0x24);
    w = (v + (v < 0 ? 1 : 0)) >> 1;
    sp -= 4u;
    wr32(sp, (u32)w);
    args.r[0] = p;
    args.r[1] = 2u;
    args.r[2] = 0u;
    args.r[3] = rd32(p + 0x28) - 2u;
    args.s[0] = (u32)w;
    args.s[1] = 2u;
    (void)tc_call(0x8c07cc22u, &args);

    /* jsr 0x8c07cc22(p, 3, w, [p+0x28]-2, s0 = v - w - 1, s1 = 2) */
    sp -= 4u;
    wr32(sp, 2u);
    v = (s32)rd32(p + 0x24);
    w = (v + (v < 0 ? 1 : 0)) >> 1;
    wr32(sp + 0x14u, (u32)v);
    wr32(sp + 0x10u, (u32)w);
    t = (u32)(v - w) - 1u;
    sp -= 4u;
    wr32(sp, t);
    args.r[0] = p;
    args.r[1] = 3u;
    args.r[2] = (u32)w;
    args.r[3] = rd32(p + 0x28) - 2u;
    args.s[0] = t;
    args.s[1] = 2u;
    (void)tc_call(0x8c07cc22u, &args);
}
