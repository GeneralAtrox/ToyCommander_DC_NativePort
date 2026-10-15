#include "tc_rt.h"

void fn_8c0109e2(void)
{
    u32 r13;
    u32 g2;
    TcArgs args = {{0, 0, 0, 0}, {0}};

    r13 = rd32(0x8c0c6be0u);
    if (r13 == 0) {
        return;
    }
    g2 = rd32(0x8c0a7788u);
    if (g2 == 2) {
        args.r[0] = r13;
        (void)tc_call(0x8c058d26u, &args);
    }
    args.r[0] = r13;
    args.r[1] = 0x28u;
    (void)tc_call(0x8c04eed8u, &args);
    wr32(0x8c0c6be0u, 0);
}
