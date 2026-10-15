#include "tc_rt.h"

/* Calls a guest function with r4..r7 set. The stack words at @(0..28,r15) are passed
 * as the callee's stack arguments, read from the frame at the time of the call. */
static u32 call_regs(u32 frame, u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args;
    u32 i;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(frame + 4 * i);
    }
    return tc_call(target, &args);
}

void fn_8c04d59a(void)
{
    /* r15 at entry is 0x8cffe000; after three pushes and add #-4 it is 0x8cffdff0. */
    u32 frame = 0x8cffdff0u;
    u32 r0v;
    u32 f1;
    u32 f2;
    u32 q;
    s32 left;

    r0v = call_regs(frame, 0x8c04f116u, 0x1374u, 0u, 0u, 0u);
    wr32(0x8c0df818u, r0v);
    r0v = call_regs(frame, 0x8c04f116u, 0xb010u, 0u, 0u, 0u);
    wr32(0x8c0df81cu, r0v);
    r0v = call_regs(frame, 0x8c0b27e4u, r0v, 0x400u, 0u, 0u);
    wr32(0x8c0df820u, r0v);

    f1 = rd32(0x8c0df818u);
    if (f1 == 0u) {
        return;
    }
    f2 = rd32(0x8c0df81cu);
    if (f2 == 0u) {
        return;
    }
    if (r0v == 0u) {
        return;
    }

    wr32(frame, 200u);
    for (;;) {
        f1 = rd32(0x8c0df818u);
        f2 = rd32(0x8c0df81cu);
        q = call_regs(frame, 0x8c0b1a46u, 8u, f1, 0x400u, f2);
        if (q == 0u) {
            (void)call_regs(frame, 0x8c04d470u, 0x8c0a0224u, 0u, 0u, 0u);
            (void)call_regs(frame, 0x8c04d82eu, 0x8c0a0224u, 0u, 0u, 0u);
            r0v = call_regs(frame, 0x8c04f0ccu, 0x2000u, 0u, 0u, 0u);
            wr32(0x8c0df82cu, r0v);
            (void)call_regs(frame, 0x8c0b3172u, 0x8c04d53au, 0u, 0u, 0u);
            return;
        }

        left = (s32)rd32(frame) - 1;
        wr32(frame, (u32)left);
        if (left <= 0) {
            return;
        }
        (void)call_regs(frame, 0x8c06c090u, q, 0u, 0u, 0u);
    }
}
