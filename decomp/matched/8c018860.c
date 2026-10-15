#include "tc_rt.h"

u32 fn_8c018860(s32 param_1, s32 param_2, s32 param_3)
{
    u32 base;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r7;
    u32 r12;
    int more;

    base = rd32(0x8c0c78a0u);
    r1 = rd32(base + 0x124u);
    r2 = rd32(base + 0x128u);
    if (r1 == r2) {
        return 0;
    }

    r7 = rd32(base + 0x118u);
    r3 = rd32(base + 0x120u);
    if (r3 != 0) {
        r7 = rd32(base + 0x120u);
        wr32(base + 0x120u, 0);
    } else {
        r3 = rd32(base + 0x124u);
        r12 = 0;
        if ((s32)r3 > 0) {
            for (;;) {
                r1 = rd32(r7);
                if (r1 == 0) {
                    break;
                }
                r3 = rd32(base + 0x124u);
                r12 = r12 + 1u;
                more = ((s32)r12 < (s32)r3);
                r7 = r7 + 0x60u;
                if (!more) {
                    break;
                }
            }
        }
    }

    r1 = rd32(0x8c0c78a0u);
    r3 = rd32(r1 + 0x11cu);
    wr32(r7 + 0x5cu, r3);
    r3 = 1u;
    r2 = rd32(0x8c0c78a0u);
    wr32(r2 + 0x11cu, r7);
    wr32(r7, r3);
    wr32(r7 + 4u, (u32)param_1);
    wr32(r7 + 8u, (u32)param_2);
    r2 = rd32((u32)param_3 + 0x18u);
    wr32(r7 + 0xcu, r2);
    r3 = rd32((u32)param_3 + 0x10u);
    wr32(r7 + 0x10u, r3);
    r2 = rd32(0x8c0c78a0u);
    r3 = rd32(r2 + 0x128u);
    r3 = r3 + 1u;
    wr32(r2 + 0x128u, r3);

    return 0;
}
