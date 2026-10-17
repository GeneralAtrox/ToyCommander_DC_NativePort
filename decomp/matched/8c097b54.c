#include "tc_rt.h"

u32 fn_8c097b54(s32 param_1)
{
    u32 r4 = (u32)param_1;

    /* tst r4,r4 / bt 0x8c097b5c */
    if (r4 == 0u) {
        /* LAB_8c097b5c: mov #0,r0 ; rts */
        return 0u;
    }

    /* LAB_8c097b58: rts ; _mov.l @(0x18,r4),r0 */
    return rd32(r4 + 0x18u);
}
