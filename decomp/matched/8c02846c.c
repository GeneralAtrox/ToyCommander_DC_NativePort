#include "tc_rt.h"

void fn_8c02846c(void)
{
    u32 r1;
    u32 r2;
    u32 r0;

    r1 = 0x8c0d220c;
    r2 = rd32(r1);
    wr32(0x8c0a5e68, r2);

    r2 = 0x8c0d2210;
    r0 = rd32(r2);
    wr32(0x8c0a5e6c, r0);

    r0 = 0x8c0d2214;
    r1 = rd32(r0);
    wr32(0x8c0a5e70, r1);

    r1 = 0x8c0d2218;
    r2 = rd32(r1);
    wr32(0x8c0a5e74, r2);
}
