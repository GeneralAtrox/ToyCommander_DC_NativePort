#include "tc_rt.h"

void fn_8c0187a0(void)
{
    u32 gp;
    u32 r1;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;

    gp = 0x8c0c78a0u;
    r4 = 0u;
    wr32(rd32(gp) + 0x128u, r4);
    wr32(rd32(gp) + 0x11cu, r4);
    r3 = rd32(gp);
    r1 = rd32(r3 + 0x118u);
    wr32(r3 + 0x120u, r1);
    r5 = rd32(gp);
    r5 = rd32(r5 + 0x118u);
    r6 = rd32(gp);
    r6 = rd32(r6 + 0x124u);
    while ((s32)r6 > 0) {
        r6 = r6 - 1u;
        wr32(r5, r4);
        wr32(r5 + 0x5cu, r4);
        r5 = r5 + 0x60u;
    }
}
