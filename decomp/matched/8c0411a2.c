#include "tc_rt.h"

u32 fn_8c0411a2(s32 param_1)
{
    u32 g1 = 0x8c0d644cu;
    u32 g2 = 0x8c0d6450u;
    u32 r5;
    u32 r6;
    u32 r2;

    r5 = rd32(g1);
    r2 = rd32(g2);
    r5 = (r5 + 3u) & 0xfffffffcu;
    r6 = (u32)param_1 + r5;
    if (r6 >= r2) {
        return 0;
    }
    wr32(g1, r6);
    return r5;
}
