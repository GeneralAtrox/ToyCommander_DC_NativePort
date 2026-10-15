#include "tc_rt.h"

void fn_8c037424(void)
{
    u32 r4;
    u32 r13;
    u32 base;

    base = rd32(0x8c0c78a0);
    if (rd32(base + 536) == 0) {
        return;
    }

    r4 = rd32(base + 528);
    while (r4 != 0) {
        r13 = rd32(r4 + 268);
        if ((rd32(r4 + 100) & 2) == 0 && rd32(r13 + 208) == 0) {
            TcArgs args = {{0, 0, 0, 0}, {0}};
            args.r[0] = r4;
            args.r[1] = 2;
            tc_call(0x8c045808, &args);
        }
        r4 = rd32(r13 + 212);
    }
}
