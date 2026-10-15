#include "tc_rt.h"

void fn_8c03d738(s32 param_1)
{
    u32 base = 0x8c0d5904u + (u32)param_1 * 620u;
    u32 x = rd32(base + 132u);
    u32 y = rd32(x + 268u);
    u32 orig;
    u32 t;
    TcArgs a = {0};

    if (rd32(y + 576u) == 0xffffffffu) {
        return;
    }
    orig = rd32(y + 576u);
    do {
        if ((s32)rd32(y + 576u) >= 3) {
            wr32(y + 576u, 1u);
        } else {
            wr32(y + 576u, rd32(y + 576u) + 1u);
        }
        t = rd32(y + 580u + rd32(y + 576u) * 28u + 24u);
    } while (t == 0u);

    if (rd32(y + 576u) != orig) {
        a.r[0] = x;
        a.r[1] = 0x40000003u;
        a.r[2] = rd32(x + 264u) + 36u;
        a.r[3] = 3u;
        (void)tc_call(0x8c041cfeu, &a);
    }
    if (rd32(y + 576u) != 1u) {
        wr32(base + 332u, 0u);
    }
}
