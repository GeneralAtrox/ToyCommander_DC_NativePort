#include "tc_rt.h"

u32 fn_8c0225ee(s32 param_1, u32 param_2)
{
    u32 r0;
    u32 r1;
    u32 r3;
    u32 r4;
    u32 r5;

    /* 8c0225ee..8c0225f2: cmp/pl r4; bf/s; delay slot mov.l r3,@r5 (r3 = 0) */
    wr32(param_2, 0);
    if (param_1 <= 0) {
        return 0;
    }

    /* 8c0225f6..8c022604: chain through global 0x8c0c78a0 */
    r3 = 0x8c0c78a0;
    r4 = (u32)param_1 - 1;
    r1 = 0x1c8;
    r4 = r4 << 2;
    r0 = rd32(r3);
    r0 = rd32(r0 + r1);
    r4 = rd32(r0 + r4);

    /* 8c022606: bt 0x8c022614 when r4 == 0 */
    if (r4 == 0) {
        return 0;
    }

    /* 8c022608..8c022612: r3 = *(r4 + 0x100); r1 = *r3; if (r1 >= 5) continue */
    r0 = 0x100;
    r3 = rd32(r4 + r0);
    r1 = rd32(r3);
    if ((s32)r1 < 5) {
        return 0;
    }

    /* 8c022618..8c022632 */
    r0 = 0x108;
    r4 = rd32(r4 + r0);
    wr32(param_2, r4);
    r5 = r4 + 0x24;
    r4 = r5 + 8;
    wrf32(r5, 0.0f);
    wrf32(r4, 0.0f);
    r4 = r4 - 4;
    wrf32(r4, 0.0f);
    return 1;
}
