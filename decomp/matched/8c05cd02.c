#include "tc_rt.h"

void fn_8c05cd02(u32 param_1, s32 param_2)
{
    TcArgs args = {0};
    u32 r11 = param_1;
    s32 r10 = param_2;
    u32 r13 = rd32(0x8c0fcfe0u);
    /* r15 after the prologue: 0x8cffe000 - 7 pushes (28) - 0x18 frame */
    u32 sp = 0x8cffe000u - 52u;
    u32 p0;
    u32 p1;
    u32 g1;
    u32 g2;
    u32 g3;
    u32 g4;
    u32 r2;
    u32 r3;

    while (r10 > 0) {
        p1 = rd16(r11 + 2u);
        g1 = rd32(0x8c0fc394u);
        p0 = rd16(r11);
        g2 = rd32(0x8c0fc3ec);
        g3 = rd32(0x8c0fc38c);

        args.r[0] = sp;
        args.r[1] = g3 + p0 * 12u;
        args.r[2] = g1 + p1 * 12u;
        (void)tc_call(g2, &args);

        args.r[0] = sp;
        r2 = tc_call(0x8c055038u, &args);
        wr32(r13, r2);

        args.r[0] = sp + 12u;
        r3 = tc_call(0x8c055038u, &args);
        g4 = rd32(0x8c0fc3b4u);
        wr32(r13 + 4u, r3 | g4);

        r10 = r10 - 1;
        r13 = r13 + 8u;
        r11 = r11 + 4u;
    }

    wr32(0x8c0fcfe0u, r13);
}
