#include "tc_rt.h"

void fn_8c055120(u32 param_1)
{
    u32 base = 0x8c0a782cu;
    u32 r13 = param_1;
    u32 r2;
    u32 r1;
    u8 b;

    r2 = rd32(base);
    r1 = rd32(base + 4u);
    wr32(r13, r2);
    wr32(r13 + 4u, r1);
    r2 = rd32(base + 8u);
    r1 = rd32(base + 12u);
    wr32(r13 + 8u, r2);
    wr32(r13 + 12u, r1);
    b = rd8(r13);
    wr8(r13, (u8)(b | 0x2u));
    b = rd8(r13 + 7u);
    wr8(r13 + 7u, (u8)((b & 0x1fu) | 0xe0u));
}
