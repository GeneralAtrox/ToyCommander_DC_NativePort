#include "tc_rt.h"

u32 fn_8c050b54(s32 param_1)
{
    u32 r0;
    u32 r2;

    /* 8c050b54: tst r4,r4 / bt 0x8c050b5e */
    if (param_1 == 0) {
        return 0;
    }
    /* 8c050b58: mov.l @(0x38,r4),r2 / tst r2,r2 / bf 0x8c050b62 */
    r2 = rd32((u32)param_1 + 0x38);
    if (r2 == 0) {
        return 0;
    }
    /* 8c050b62: mov.l @(0x38,r4),r0 / mov #0x50,r1 / mov.l @(r0,r1),r0 */
    r0 = rd32((u32)param_1 + 0x38);
    r0 = rd32(r0 + 0x50);
    return r0;
}
