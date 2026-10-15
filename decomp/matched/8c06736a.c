#include "tc_rt.h"

/* Callee 0x8c0b61cc: r4, r5, r6 are the arguments. */
static u32 call_8c0b61cc(u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    return tc_call(0x8c0b61ccu, &a);
}

/* One of the four per-entry checks in the original (0x8c06738c, 0x8c0673d0, ...). */
static void blk_8c06736a(u32 p)
{
    u32 r4;
    u32 r2;
    u32 r3;

    r4 = rd32(p);
    if ((r4 & 1u) == 0u) {
        return;
    }
    if ((r4 & 8u) == 0u) {
        return;
    }
    r2 = rd32(p);
    if ((r2 & 2u) == 0u) {
        r4 = 0xfffffffeu;
        r3 = rd32(p);
        if ((r3 & 4u) != 0u) {
            r4 = call_8c0b61cc(rd32(p + 8u), p + 0x14u, rd32(p + 0xcu));
        }
    } else {
        r4 = call_8c0b61cc(rd32(p + 4u), p + 0x14u, rd32(p + 0xcu));
    }
    if (r4 != 0u) {
        wr32(p + 0x10u, r4);
    } else {
        r2 = rd32(p);
        wr32(p, r2 & 0xfffffffeu);
    }
}

void fn_8c06736a(void)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 p = 0x8c0fd894u;
    u32 counter = 4u;

    tc_call(0x8c0671b0u, &a);

    do {
        blk_8c06736a(p);
        p += 0x614u;
        counter -= 1u;
        blk_8c06736a(p);
        p += 0x614u;
        counter -= 1u;
        blk_8c06736a(p);
        p += 0x614u;
        counter -= 1u;
        blk_8c06736a(p);
        p += 0x614u;
        counter -= 1u;
    } while (counter != 0u);
}
