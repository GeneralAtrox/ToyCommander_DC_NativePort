#include "tc_rt.h"

u32 fn_8c010b74(s32 param_1, s32 param_2)
{
    u32 r4;
    u32 r1;
    u32 r3;

    /* 8c010b74: bail out if bit 1 of the word at +100 is set */
    if ((rd32((u32)param_1 + 100) & 2) != 0) {
        return 0;
    }

    /* 8c010b7c: r4 = *(param_1 + 268) + 580 + 84 */
    r4 = rd32((u32)param_1 + 268) + 580 + 84;

    /* 8c010b86: bail out if *(r4 + 0x18) == 0 */
    if (rd32(r4 + 0x18) == 0) {
        return 0;
    }

    /* 8c010b8c: bail out if *(r4 + 0x14) >= 99 (signed) */
    r1 = rd32(r4 + 0x14);
    if ((s32)r1 >= 99) {
        return 0;
    }

    /* 8c010b94: *(r4 + 0x14) += param_2; store; clamp to 99 if > 99 (signed) */
    r3 = rd32(r4 + 0x14) + (u32)param_2;
    wr32(r4 + 0x14, r3);
    if ((s32)r3 > 99) {
        wr32(r4 + 0x14, 99);
    }

    /* 8c010ba6: return 1 */
    return 1;
}
