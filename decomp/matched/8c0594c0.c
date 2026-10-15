#include "tc_rt.h"

void fn_8c0594c0(s32 param_1, s32 param_2, s32 param_3, u32 param_4)
{
    TcArgs args = {{0}, {0}, {0}};
    u32 p1 = (u32)param_1;
    u32 p2 = (u32)param_2;
    u32 p3 = (u32)param_3;
    u32 p4 = param_4;
    u32 r9;
    u32 r3;
    u32 r6;
    u32 r11;
    u32 t;

    /* r15 at entry is 0x8cffe000; the frame is 32 bytes below it. */
    r9 = rd32(p1 + 0x550);
    r3 = rd32(p1 + 0x570);
    if ((s32)r3 < 3) {
        wr32(p1 + 0x570, 3u);
    }
    wr32(p1 + 0x578, p2);
    wr32(p1 + 0x580, p3);
    wr32(p1 + 0x584, p4);

    if ((rd32(p1 + 0x59c) & 8u) != 0) {
        /* 8c059500: one call, then return. */
        wr32(0x8cffdfdcu, p4);
        wr32(0x8cffdfd8u, p3);
        args.r[0] = r9;
        args.r[1] = 0x70000008u;
        args.r[2] = p2;
        args.r[3] = rd32(p1 + 0x57c);
        args.s[0] = p3;
        args.s[1] = p4;
        (void)tc_call(0x8c07cc22u, &args);
        return;
    }

    /* 8c059514 */
    t = p3 - 3u;
    if ((s32)rd32(p1 + 0x570) > (s32)t) {
        wr32(p1 + 0x570, t);
    }

    wr32(0x8cffdfdcu, p4);
    r3 = rd32(p1 + 0x570);
    wr32(0x8cffdfd8u, r3);
    args.r[0] = r9;
    args.r[1] = 0x70000008u;
    args.r[2] = p2;
    args.r[3] = rd32(p1 + 0x57c);
    args.s[0] = r3;
    args.s[1] = p4;
    (void)tc_call(0x8c07cc22u, &args);

    wr32(0x8cffdfd4u, p4);
    r3 = rd32(p1 + 0x570);
    r11 = p3 - r3;
    wr32(0x8cffdfe0u, r3);
    wr32(0x8cffdfd0u, r11);
    r6 = rd32(0x8cffdfe0u);
    args.r[0] = r9;
    args.r[1] = 0x70000009u;
    args.r[2] = r6 + p2;
    args.r[3] = rd32(p1 + 0x57c);
    args.s[0] = r11;
    args.s[1] = p4;
    (void)tc_call(0x8c07cc22u, &args);

    /* Tail call (bra) to 0x8c059440 with r4 = guest pointer p1. */
    {
        TcArgs tail = {{0}, {0}, {0}};
        tail.r[0] = p1;
        (void)tc_call(0x8c059440u, &tail);
    }
    return;
}
