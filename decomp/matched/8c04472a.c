#include "tc_rt.h"

/* Calls a guest function with integer args r4..r6. The stack words at sp..sp+28 are passed as the
 * callee's stack arguments, as the original's @(0,r15)..@(28,r15) would be at the call. */
static u32 call_sp(u32 target, u32 sp, u32 r4, u32 r5, u32 r6)
{
    TcArgs args = {0};
    u32 i;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }
    return tc_call(target, &args);
}

u32 fn_8c04472a(s32 param_1)
{
    u32 r13 = (u32)param_1;
    u32 sp = 0x8cffdfd8u; /* r15 at entry 0x8cffe000, minus 0x28 of frame */
    u32 r12 = sp + 4u;
    u32 p;
    u32 eq;
    u32 r0;
    f32 a0;
    f32 a1;
    f32 a2;
    f32 b0;
    f32 b1;
    f32 b2;

    a0 = rdf32(r13 + 0x48);
    p = rd32(r13 + 0x20);
    b0 = rdf32(p + 0x24);
    a1 = rdf32(r13 + 0x4c);
    b1 = rdf32(p + 0x28);
    a2 = rdf32(r13 + 0x50);
    b2 = rdf32(p + 0x2c);

    /* fcmp/eq chain: r2 = 1 only if all three pairs are equal. */
    if (a0 == b0 && a1 == b1 && a2 == b2) {
        eq = 1u;
    } else {
        eq = 0u;
    }
    wr32(sp, eq);

    if (eq != 0) {
        r0 = call_sp(0x8c062bea, sp, r13 + 0x24, rd32(r13 + 0x20), 0);
        if (r0 != 0) {
            return 1;
        }
    }

    /* Path to the store is: call A == 0, and then (call B == 0, or second call A == 0).
     * Otherwise the tail path runs. Short-circuit order matches the original call order. */
    if (call_sp(0x8c0437cc, sp, r12, r13, 0) == 0 &&
        (call_sp(0x8c044418, sp, r12, r13, 0) == 0 ||
         call_sp(0x8c0437cc, sp, r12, r13, 0) == 0)) {
        r0 = rd32(r13 + 0x58);
        call_sp(r0, sp, r13, r13, 0);
        wr32(r13 + 8, 0xffffffffu);
        return 0;
    }

    call_sp(0x8c04efa8, sp, r13 + 0x24, rd32(r13 + 0x20), 0x30);
    call_sp(0x8c044686, sp, r12, r13, 0);
    return 1;
}
