#include "tc_rt.h"

void fn_8c025ca0(void)
{
    u32 r13;
    u32 r4;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    r13 = rd32(rd32(0x8c0c78a0u) + 492u);
    while (r13 != 0) {
        r4 = rd32(r13 + 264u);
        if ((rd32(r4 + 0x30u) & 0x80000001u) == 0x80000001u) {
            args.r[0] = r4;
            (void)tc_call(0x8c053f18u, &args);
        }
        r4 = rd32(r13 + 268u);
        r13 = rd32(r4 + 0x78u);
    }
}
