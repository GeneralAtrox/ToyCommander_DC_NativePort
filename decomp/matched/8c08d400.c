#include "tc_rt.h"

/* jsr/bsr with r4 = r4value and no other argument registers set. */
static u32 call_r4(u32 target, u32 r4value)
{
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    a.r[0] = r4value;
    return tc_call(target, &a);
}

/* 8c08d46a: call 0x8c097452(r14), then return the local at @(0,r15). */
static s32 tail_46a(u32 r14)
{
    (void)call_r4(0x8c097452u, r14);
    return (s32)rd32(0x8cffdff0u);
}

/* 8c08d474: call through @(0x30,r14), then store 0x7df at r14+0x1c4. */
static void tail_474(u32 r14)
{
    (void)call_r4(rd32(r14 + 0x30u), r14);
    wr32(r14 + 0x1c4u, 0x7dfu);
}

s32 fn_8c08d400(s32 param_1)
{
    u32 r14 = (u32)param_1;
    u32 r13 = 0u;
    u32 r0;

    if ((rd8(r14 + 0xbau) & 0x80u) == 0u) {
        r0 = call_r4(rd32(r14 + 0x20u), r14);
        if ((s32)r0 < 0) {
            return (s32)r0;
        }
        r13 = 1u;
    }

    r0 = call_r4(0x8c0973d8u, r14);
    if ((s32)r0 < 0) {
        if (r13 != 0u) {
            (void)call_r4(rd32(r14 + 0x24u), r14);
        }
        return (s32)0xfffff837u;
    }

    r0 = call_r4(0x8c097534u, r14);
    wr32(0x8cffdff0u, r0);
    if ((s32)r0 < 0) {
        if (r13 != 0u) {
            (void)call_r4(rd32(r14 + 0x24u), r14);
        }
        return tail_46a(r14);
    }
    if (r13 == 0u) {
        r0 = call_r4(rd32(r14 + 0x20u), r14);
        wr32(0x8cffdff0u, r0);
        if ((s32)r0 < 0) {
            return tail_46a(r14);
        }
    }
    tail_474(r14);
    return 0x7df;
}
