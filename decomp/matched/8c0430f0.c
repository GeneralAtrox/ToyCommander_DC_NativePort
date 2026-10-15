#include "tc_rt.h"

void fn_8c0430f0(s32 param_1)
{
    u32 g = 0x8c0c73d4u;
    u32 p = (u32)param_1 * 0x2cu + rd32(rd32(g));
    u32 q;
    u32 cur;
    u32 b;

    if (rd32(p + 0x10) != 0xffffffffu) {
        q = rd32(p + 0x10) * 0x2cu + rd32(rd32(g));
        wr32(q + 0x4, rd32(q + 0x4) - 1u);
    }
    wr32(p, 0u);
    cur = rd32(rd32(g) + 0x8);
    if (cur == 0u || p < cur) {
        wr32(rd32(g) + 0x8, p);
    }
    b = rd32(g);
    wr32(b + 0xc, rd32(b + 0xc) - 1u);
}
