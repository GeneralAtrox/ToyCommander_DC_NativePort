#include "tc_rt.h"

s32 fn_8c08e22c(u32 param_1, u32 param_2, u32 param_3, u32 param_4, s32 param_5, u32 param_6)
{
    u32 sp;
    u32 r14;
    s32 r4;
    s32 r5;
    TcArgs args = { { 0u, 0u, 0u, 0u },
                    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                    { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                    { 0u, 0u, 0u, 0u } };

    /* r15 after the prologue: entry r15 0x8cffe000 minus the pushes (8) and the 0x10 frame */
    sp = 0x8cffe000u - 0x18u;

    r14 = rd32(0x8c1146e4u);
    wr32(sp + 0x0u, param_1);
    wr32(sp + 0x4u, param_2);
    wr32(sp + 0x8u, param_3);
    wr32(sp + 0xcu, param_4);

    if (param_5 == 0) {
        return 0;
    }

    r5 = (s32)rd32(0x8c1146ecu);
    r4 = 0;
    if (r5 > 0) {
        do {
            if (rd32(r14 + 0x18u) == 0u) {
                break;
            }
            r4 = r4 + 1;
            r14 = r14 + 0x20u;
        } while (r4 < r5);
    }

    if (r4 >= r5) {
        return 0;
    }

    wr32(r14 + 0x18u, (u32)param_5);
    wr32(sp - 0x4u, param_6);
    wr32(sp - 0x8u, (u32)param_5);
    wr32(sp - 0xcu, param_4);

    args.r[0] = r14;
    args.r[1] = param_1;
    args.r[2] = param_2;
    args.r[3] = param_3;
    args.s[0] = param_4;
    args.s[1] = (u32)param_5;
    args.s[2] = param_6;
    (void)tc_call(0x8c08e1d0u, &args);

    return (s32)r14;
}
