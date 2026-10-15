#include "tc_rt.h"

void fn_8c02848e(void)
{
    u32 r0;
    u32 r1;
    u32 r2;

    r0 = rd32(0x8c0a5e68);
    wr32(0x8c0d220c, r0);
    r1 = rd32(0x8c0a5e6c);
    wr32(0x8c0d2210, r1);
    r2 = rd32(0x8c0a5e70);
    wr32(0x8c0d2214, r2);
    r0 = rd32(0x8c0a5e74);
    wr32(0x8c0d2218, r0);
}
