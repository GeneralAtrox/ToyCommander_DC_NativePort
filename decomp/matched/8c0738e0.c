#include "tc_rt.h"

void fn_8c0738e0(void)
{
    u32 r3 = 0x8c0a2748u;
    u32 r4 = 0x8c111ef0u;
    u32 r2;
    u32 r1;

    /* copy 4 bytes from @r3+ to @r4 (byte at a time, r2 walks the destination) */
    r2 = r4;
    r1 = rd8(r3);
    r3 += 1;
    wr8(r2, (u8)r1);
    r2 += 1;
    r1 = rd8(r3);
    r3 += 1;
    wr8(r2, (u8)r1);
    r2 += 1;
    r1 = rd8(r3);
    r3 += 1;
    wr8(r2, (u8)r1);
    r2 += 1;
    r1 = rd8(r3);
    r3 += 1;
    wr8(r2, (u8)r1);

    r2 = 0;
    r1 = 1;
    wr32(r4 + 0x14u, r2);
    wr32(0x8c111fe0u, r1);
}
