#include "tc_rt.h"

s32 fn_8c06e66e(s32 param_1, s32 param_2, s32 param_3)
{
    u32 base = (u32)param_1;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;

    if (param_1 == 0) {
        return -1;
    }

    r0 = (u32)param_3;
    if (r0 == 0) {
        /* 8c06e682 */
        r2 = rd32(base + 260u);
        wr32(base + 264u, r2);
    } else if (r0 == 2) {
        /* 8c06e68c */
        r3 = rd32(base + 256u);
        r1 = rd32(base + 260u);
        r1 = r3 + r1;
        wr32(base + 264u, r1);
    }

    /* 8c06e69a */
    r2 = rd32(base + 264u);
    r2 = r2 + (u32)param_2;
    wr32(base + 264u, r2);
    r3 = rd32(base + 256u);
    r1 = rd32(base + 260u);
    r2 = rd32(base + 264u);
    r1 = r3 + r1;
    if (r2 > r1) {
        /* 8c06e6b4 */
        r3 = rd32(base + 256u);
        r1 = rd32(base + 260u);
        r1 = r3 + r1;
        wr32(base + 264u, r1);
    }

    /* 8c06e6c2 */
    r3 = rd32(base + 260u);
    r2 = rd32(base + 264u);
    if (!(r2 >= r3)) {
        /* 8c06e6ce */
        r3 = rd32(base + 260u);
        wr32(base + 264u, r3);
    }

    /* 8c06e6d6 */
    r3 = rd32(base + 260u);
    r0 = rd32(base + 264u);
    return (s32)(r0 - r3);
}
