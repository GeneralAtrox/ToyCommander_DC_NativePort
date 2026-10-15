#include "tc_rt.h"

void fn_8c03e81c(void)
{
    u32 r12 = 0x8c0d5904u;
    u32 r13 = 0u;
    TcArgs args = {{0u}};

    do {
        if ((rd32(r12) & 0xbu) != 0u) {
            args.r[0] = r13;
            (void)tc_call(0x8c03d4e4u, &args);
        }

        r12 += 0x26cu;
        r13 += 1u;
        if ((rd32(r12) & 0xbu) != 0u) {
            args.r[0] = r13;
            (void)tc_call(0x8c03d4e4u, &args);
        }

        r12 += 0x26cu;
        r13 += 1u;
        if ((rd32(r12) & 0xbu) != 0u) {
            args.r[0] = r13;
            (void)tc_call(0x8c03d4e4u, &args);
        }

        r12 += 0x26cu;
        r13 += 1u;
        if ((rd32(r12) & 0xbu) != 0u) {
            args.r[0] = r13;
            (void)tc_call(0x8c03d4e4u, &args);
        }

        r13 += 1u;
        r12 += 0x26cu;
    } while ((s32)r13 < 4);
}
