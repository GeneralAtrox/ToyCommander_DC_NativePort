#include "tc_rt.h"

u32 fn_8c050c06(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 r0;
    u32 r2;
    u32 r3;

    if (r4 == 0) {
        return 0;
    }
    r4 = rd32(r4 + 0x38);
    if (r4 == 0) {
        return 0;
    }
    if (r5 == 0) {
        r0 = rd32(r4);
        r3 = 0xFFFFFFEFu;
        r0 = r0 | 0x8u;
    } else {
        wr32(r4 + 0x930u, 0);
        wr32(r4 + 0x5Cu, 0);
        r0 = rd32(r4);
        r3 = 0xFFFFFFF7u;
        r0 = r0 | 0x10u;
    }
    r2 = r0;
    r2 = r2 & r3;
    wr32(r4, r2);
    return 1;
}
