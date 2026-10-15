#include "tc_rt.h"

void fn_8c05520a(u32 param_1)
{
    u32 g = 0x8c0a782cu;
    u32 r2;
    u32 r1;
    u8 b;

    r2 = rd32(g);
    r1 = rd32(g + 0x4u);
    wr32(param_1, r2);
    wr32(param_1 + 0x4u, r1);
    r2 = rd32(g + 0x8u);
    r1 = rd32(g + 0xcu);
    wr32(param_1 + 0x8u, r2);
    wr32(param_1 + 0xcu, r1);

    b = rd8(param_1 + 0x7u);
    b = (u8)((b & 0x1fu) | 0xe0u);
    wr8(param_1 + 0x7u, b);

    b = rd8(param_1 + 0x7u);
    wr8(param_1 + 0x7u, (u8)(b | 0x4u));

    b = rd8(param_1 + 0xau);
    wr8(param_1 + 0xau, (u8)(b | 0x10u));
}
