#include "tc_rt.h"

void fn_8c0204a2(s32 param_1, s32 param_2)
{
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r4;

    /* tst r4,r4 / bt: nothing to do when param_1 == 0 */
    if (param_1 == 0) {
        return;
    }

    r4 = (u32)param_1;
    /* cmp/eq #-1 / bf: -1 means "use the global at 0x8c0a72bc" */
    if ((s32)r4 == -1) {
        r4 = rd32(0x8c0a72bcu);
    }

    /* add #-1, shll2: index = (r4 - 1) * 4 */
    r4 = r4 - 1u;
    r4 = r4 << 2;

    /* table lookup: rd32(rd32(0x8c0c78a0) + 0x1c8) + index */
    r0 = rd32(0x8c0c78a0u);
    r0 = rd32(r0 + 0x1c8u);
    r4 = rd32(r0 + r4);

    /* r3 = *(*(r4 + 0x100)) */
    r3 = rd32(r4 + 0x100u);
    r3 = rd32(r3);

    /* cmp/ge #7 / bf: return unless (s32)r3 >= 7 */
    r2 = 7u;
    if ((s32)r3 < (s32)r2) {
        return;
    }

    /* tst r5,r5 / bt: flag word at r4+100, set bit 0x200 or clear bit 0x200 */
    if (param_2 == 0) {
        r2 = rd32(r4 + 100u);
        r2 = r2 & 0xfffffdffu;
    } else {
        r2 = rd32(r4 + 100u);
        r2 = r2 | 0x200u;
    }
    wr32(r4 + 100u, r2);
}
