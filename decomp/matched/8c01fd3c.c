#include "tc_rt.h"

void fn_8c01fd3c(s32 param_1)
{
    u32 r4;
    u32 r0;
    u32 r2;

    r4 = (u32)param_1;

    /* mov.l 0x8c0a5ac4 ; tst r3,r3 ; bt end */
    if (rd32(0x8c0a5ac4u) == 0) {
        return;
    }

    /* tst r4,r4 ; bt end */
    if (r4 == 0) {
        return;
    }

    /* cmp/eq #-1 ; bf skip ; r4 = *(0x8c0a72bc) */
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }

    /* r0 = *(0x8c0c78a0) ; r0 = *(r0 + 0x1c8) ; r4 = *(r0 + (r4 - 1) * 4) */
    r4 = r4 + 0xffffffffu;
    r4 = r4 << 2;
    r0 = rd32(0x8c0c78a0u);
    r0 = rd32(r0 + 0x1c8u);
    r4 = rd32(r0 + r4);

    /* r2 = *(r4 + 0x64) & 0xfffffffd ; *(r4 + 0x64) = r2 */
    r2 = rd32(r4 + 0x64u);
    r2 = r2 & 0xfffffffdu;
    wr32(r4 + 0x64u, r2);
}
