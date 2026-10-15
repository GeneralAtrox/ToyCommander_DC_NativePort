#include "tc_rt.h"

void fn_8c03a45c(s32 param_1)
{
    u32 a;
    u32 b;
    u32 c;
    u32 p;
    s32 count;

    a = rd32((u32)param_1 + 0x10cu);
    b = rd32(a + 0x20cu);
    if (b == 0u) {
        return;
    }
    if (rd32(b + 0x40u) == 0u) {
        return;
    }
    c = rd32(a + 0x210u);
    p = rd32(c + 0x14u);
    count = (s32)rd32(b + 0x40u);
    if (count > 0) {
        do {
            count = count - 1;
            wr32(p, 0u);
            p = p + 4u;
        } while (count > 0);
    }
}
