#include "tc_rt.h"

void fn_8c033e04(s32 param_1)
{
    u32 b;
    u32 t;
    u32 r13;
    s32 r7;
    u32 r5;
    u32 r12;
    u32 r1;
    u32 r2;
    u32 r3;

    b = rd32(0x8c0c78a0u);
    if (rd32(b + 0x13cu) == 0) {
        return;
    }
    if (param_1 == 0) {
        return;
    }
    t = rd32(b + 0x1c8u);
    r13 = rd32(t + ((u32)(param_1 - 1) << 2));
    r3 = rd32(r13 + 0x38cu);
    if (r3 == 0) {
        return;
    }
    r7 = (s32)r3;
    r5 = rd32(b + 0x130u);
    r12 = b + 0x130u;
    if (r5 == 0) {
        return;
    }
    for (;;) {
        if (rd32(r5 + 0x14u) == (u32)param_1) {
            if ((s32)rd32(r5 + 0xcu) < 12) {
                r2 = rd32(r5 + 0xcu) + 1;
                wr32(r5 + 0xcu, r2);
            } else {
                r1 = rd32(r5 + 8u);
                wr32(r12, r1);
                wr32(r5 + 4u, 0);
                r3 = rd32(r13 + 0x38cu) - 1;
                wr32(r13 + 0x38cu, r3);
                r2 = rd32(0x8c0c78a0u);
                r3 = rd32(r2 + 0x13cu) - 1;
                wr32(r2 + 0x13cu, r3);
                r1 = rd32(0x8c0c78a0u);
                r1 = rd32(r1 + 0x134u);
                r12 = r5;
                if (r1 == 0 || r12 < r1) {
                    r3 = rd32(0x8c0c78a0u);
                    wr32(r3 + 0x134u, r12);
                }
            }
            r7 = r7 - 1;
            if (r7 == 0) {
                return;
            }
        }
        r12 = r5 + 8;
        r5 = rd32(r5 + 8u);
        if (r5 == 0) {
            return;
        }
    }
}
