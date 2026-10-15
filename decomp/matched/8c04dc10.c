#include "tc_rt.h"

u32 fn_8c04dc10(s32 param_1)
{
    /* r15 after the prologue. The original keeps its frame on the guest stack:
     * [sp+0] is the out-parameter the callee fills, [sp+4] holds param_1. */
    u32 sp = 0x8cffdff4u;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f}};
    u32 r0;

    /* mov.l r4,@(0x4,r15) sits in the delay slot of bt/s, so it runs on both paths. */
    wr32(sp + 4u, (u32)param_1);
    if (param_1 == 0) {
        return 0u;
    }

    args.r[0] = (u32)param_1;
    args.r[1] = sp;
    r0 = tc_call(0x8c0b2840u, &args);
    if (r0 == 0u) {
        return 0u;
    }
    return rd32(sp);
}
