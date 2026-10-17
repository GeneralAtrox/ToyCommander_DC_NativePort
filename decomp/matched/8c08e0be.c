#include "tc_rt.h"

void fn_8c08e0be(void)
{
    TcArgs a;
    u32 r4;

    r4 = rd32(0x8c1146e0u);
    if (r4 != 0u) {
        a.r[0] = r4;
        a.r[1] = 0u;
        a.r[2] = 0u;
        a.r[3] = 0u;
        (void)tc_call(0x8c04c1beu, &a);
    }

    r4 = rd32(0x8c1146e4u);
    if (r4 != 0u) {
        a.r[0] = r4;
        a.r[1] = 0u;
        a.r[2] = 0u;
        a.r[3] = 0u;
        (void)tc_call(0x8c04c1beu, &a);
    }

    wr32(0x8c1146e0u, 0u);
    wr32(0x8c1146e4u, 0u);
}
