#include "tc_rt.h"

/* Copies the caller frame words @(0,r15)..@(28,r15) into the callee's stack arguments. */
static void load_stack_words(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

u32 fn_8c01ffe4(s32 param_r4, s32 param_r5)
{
    TcArgs args = {0};
    u32 sp;
    u32 base;
    u32 idx;
    u32 p1;
    u32 x;
    u32 y;
    u32 q;
    u32 r8;
    u32 node;
    u32 r10;
    u32 r11;
    u32 r3;
    u32 r9;
    f32 f0;
    f32 f1;
    f32 f2;

    /* r15 at entry is 0x8cffe000; 7 register saves (28 bytes) and a 20 byte frame below it. */
    sp = 0x8cffe000u - 48u;
    base = rd32(0x8c0c78a0u);
    wr32(sp, (u32)param_r5);
    idx = ((u32)param_r4 - 1u) << 2;
    p1 = rd32(base + 0x1c8u);
    x = rd32(p1 + idx);
    y = rd32(rd32(x + 0x100u));
    if ((s32)y < 2) {
        return 0u;
    }
    q = rd32(x + 0x108u);
    r8 = q + 0x24u;
    f0 = rdf32(0x8c0200f4u);
    wrf32(sp + 4u, f0);
    node = rd32(base + 0x234u);
    r10 = 0u;
    while (node != 0u) {
        r11 = rd32(node + 0x10cu);
        r3 = rd32(node + 0x64u);
        if ((r3 & 2u) == 0u && rd32(r11 + 0x124u) == rd32(sp)) {
            r9 = rd32(node + 0x108u);
            args.r[0] = sp + 8u;
            args.r[1] = r8;
            args.r[2] = r9 + 0x24u;
            load_stack_words(&args, sp);
            tc_call(0x8c01ea0cu, &args);

            args.r[0] = sp + 8u;
            load_stack_words(&args, sp);
            f1 = tc_callf(0x8c0612e4u, &args);
            f2 = rdf32(sp + 4u);
            if (f2 > f1) {
                wrf32(sp + 4u, f1);
                r10 = rd32(node + 0x84u);
            }
        }
        node = rd32(r11 + 0x2bcu);
    }
    return r10;
}
