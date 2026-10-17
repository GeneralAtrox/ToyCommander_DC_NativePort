#include "tc_rt.h"

void fn_8c0990f6(u32 param_1)
{
    TcArgs args = { {0}, {0}, {0}, {0} };
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r12;
    u32 r13;
    u32 r14;

    r2 = rd32(param_1);
    r13 = rd32(param_1) + 0xd0u;
    r1 = rd32(r2 + 4u);
    r12 = 0u;
    if ((s32)r1 > 0) {
        do {
            r14 = rd32(r13 + 0x5cu);
            if (r14 != 0u) {
                do {
                    args.r[0] = r14;
                    (void)tc_call(0x8c0990dau, &args);
                    r14 = rd32(r14 + 8u);
                } while (r14 != 0u);
            }
            r2 = rd32(param_1);
            r12 = r12 + 1u;
            r3 = rd32(r2 + 4u);
            r13 = r13 + 0x70u;
        } while ((s32)r12 < (s32)r3);
    }
}
