#include "tc_rt.h"

u32 fn_8c01f778(s32 param_1, s32 param_2)
{
    u32 r4;
    u32 a;
    u32 b;
    u32 c;
    u32 e;
    u32 g;
    u32 h;

    r4 = (u32)param_1;
    if (param_1 == -1) {
        r4 = rd32(0x8c0a72bcu);
    }

    /* index = (r4 - 1) * 4 into the table at *(0x8c0c78a0) + 456 */
    r4 = ((r4 - 1u) << 2);
    a = rd32(rd32(0x8c0c78a0u) + 456u);
    b = rd32(a + r4);

    c = rd32(b + 256u);
    if ((s32)rd32(c) < 5) {
        return 0u;
    }

    e = rd32(b + 268u);
    if ((s32)param_2 > 0) {
        g = rd32(a + (((u32)param_2 - 1u) << 2));
        h = rd32(e + 176u);
        if (h == g) {
            return 1u;
        }
        return 0u;
    }

    if (rd32(e + 176u) != 0u) {
        return 1u;
    }
    return 0u;
}
