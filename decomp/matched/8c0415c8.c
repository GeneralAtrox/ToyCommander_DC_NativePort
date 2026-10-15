#include "tc_rt.h"

void fn_8c0415c8(void)
{
    TcArgs args = {{0}};
    u32 r12;
    u32 r2;

    args.r[0] = 0x8c0d64c8u;
    args.r[1] = 9u;
    args.r[2] = rd32(0x8c0d644cu);
    r12 = tc_call(0x8c04139eu, &args);
    if (r12 != 0u) {
        args.r[0] = 0x8c0d6454u;
        args.r[1] = 0x8c0d6478u;
        args.r[2] = 0xcu;
        (void)tc_call(0x8c04efa8u, &args);
        r2 = rd32(0x8c0d644cu);
        wr32(0x8c0d6460u, r2);
        r2 = rd32(0x8c0d644cu);
        r12 = r12 + r2;
        wr32(0x8c0d6464u, r12);
        wr32(0x8c0d644cu, r12);
    }
}
