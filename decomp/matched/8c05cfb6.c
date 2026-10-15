#include "tc_rt.h"

/* Calls a guest function with r4 and r5 set; the other argument registers are not compared. */
static u32 call_r4_r5(u32 target, u32 r4v, u32 r5v)
{
    TcArgs a = {{r4v, r5v, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    return tc_call(target, &a);
}

u32 fn_8c05cfb6(s32 param_1)
{
    /* r15 after the prologue. The code does not give it; the harness uses this frame base. */
    u32 sp = 0x8cffdfe0u;
    u32 p = (u32)param_1;
    u32 r0v;
    u32 r3;
    u32 r5;

    wr32(sp, p);
    (void)call_r4_r5(0x8c060cb8u, sp + 4u, rd32(p + 0x34u));
    if (rd32(sp + 8u) == 0u) {
        return 0u;
    }
    wr32(0x8c0fcfe4u, 0u);
    do {
        r0v = call_r4_r5(0x8c05327cu, rd32(sp + 4u), 0u);
        r5 = rd32(rd32(0x8c0fc398u));
        if (r0v != 0u && (r5 & 0x10u) != 0u) {
            r3 = 8u;
        } else {
            r3 = 4u;
        }
        wr32(0x8c0fcfe8u, r3);
        r0v = call_r4_r5(0x8c060cc4u, sp + 4u, 0x8c05cfa4u);
    } while (r0v != 0u);
    return rd32(0x8c0fcfe4u);
}
