#include "tc_rt.h"

void fn_8c044860(void)
{
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r0;

    r3 = 0x8c0c78a0u;
    r0 = 0x000000ccu;
    r4 = rd32(r3);
    r4 = rd32(r0 + r4);
    r2 = rd32(r4);
    r2 = r2 + 1u;
    wr32(r4, r2);
}
