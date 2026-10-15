#include "tc_rt.h"

s32 fn_8c03d4e4(s32 param_1)
{
    TcArgs args = { 0 };
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;

    /* r12 = param_1 * 620 + 0x8c0d5904 */
    r12 = (u32)param_1 * 620u + 0x8c0d5904u;
    r2 = rd32(r12 + 156u);
    if (r2 == 0u) {
        return 0;
    }
    r11 = 0u;
    r5 = rd32(r12 + 132u);
    r6 = 2u;
    if (r5 == 0u) {
        r7 = rd32(r12 + 156u);
    } else {
        r2 = rd32(r5 + 100u);
        wr32(r5 + 100u, r2 & 0xfffffffeu);
        r4 = rd32(r5 + 268u);
        wr32(r4 + 320u, r11);
        r2 = rd32(r12 + 156u);
        r4 = r12 + 160u;
        r7 = r11;
        if ((s32)r2 > 0) {
            for (;;) {
                r3 = rd32(r4);
                if (r3 == r5) {
                    r7 += 1u;
                    r4 += 4u;
                    break;
                }
                r7 += 1u;
                r2 = rd32(r12 + 156u);
                r4 += 4u;
                if ((s32)r7 >= (s32)r2) {
                    break;
                }
            }
        }

        r2 = rd32(r12 + 156u);
        r10 = r7;
        if ((s32)r10 < (s32)r2) {
            do {
                r13 = rd32(r4);
                r9 = rd32(r13 + 268u);
                r3 = rd32(r13 + 100u);
                if ((r3 & r6) == 0u) {
                    r1 = rd32(r9 + 336u);
                    if (r1 != 0u) {
                        goto LAB_8c03d5c0;
                    }
                }
                r10 += 1u;
                r3 = rd32(r12 + 156u);
                r4 += 4u;
            } while ((s32)r10 < (s32)r3);
        }
    }

    r4 = r12 + 160u;
    r10 = r11;
    if ((s32)r7 > 0) {
        do {
            r13 = rd32(r4);
            r9 = rd32(r13 + 268u);
            r3 = rd32(r13 + 100u);
            if ((r3 & r6) == 0u) {
                r1 = rd32(r9 + 336u);
                if (r1 != 0u) {
                    goto LAB_8c03d5c0;
                }
            }
            r10 += 1u;
            r4 += 4u;
        } while ((s32)r10 < (s32)r7);
    }
    return 0;

LAB_8c03d5c0:
    r2 = rd32(r13 + 100u);
    wr32(r13 + 100u, r2 | 1u);
    r4 = rd32(r13 + 268u);
    wr32(r4 + 320u, r12);
    if (r13 == r5) {
        return (s32)r5;
    }

    args.r[0] = r12;
    args.r[1] = r5;
    (void)tc_call(0x8c03d100u, &args);

    args.r[0] = r12;
    args.r[1] = r13;
    (void)tc_call(0x8c03d474u, &args);

    wr32(r12 + 132u, r13);
    wr32(r12 + 140u, r11);

    args.r[0] = r12;
    args.r[1] = r13;
    (void)tc_call(0x8c03d3ecu, &args);
    return (s32)r13;
}
