#include "tc_rt.h"

void fn_8c097bb0(void)
{
    u32 r3;
    u32 r10;
    u32 r12;
    u32 r14;
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};

    r10 = 0;
    r3 = rd32(0x8c115474u);
    if (r3 != 0) {
        r12 = r10;
        r14 = r10;
        r3 = rd32(0x8c115478u);
        if ((s32)r3 > 0) {
            do {
                a.r[0] = rd32(0x8c115474u) + r14;
                (void)tc_call(0x8c08e4bau, &a);
                r3 = rd32(0x8c115478u);
                r12 = r12 + 1u;
                r14 = r14 + 0x68u;
            } while ((s32)r12 < (s32)r3);
        }
        a.r[0] = rd32(0x8c115474u);
        (void)tc_call(0x8c04c1beu, &a);
    }
    wr32(0x8c115474u, r10);
}
