#include "tc_rt.h"

u32 fn_8c0397a2(u32 param_1, s32 param_2)
{
    u32 r2;
    u32 r4;

    /* tst r4,r4 / bt -> return 0 */
    if (param_1 == 0) {
        return 0;
    }
    /* cmp/ge r2,r5 with r2 = 1 / bf -> return 0 */
    if (param_2 < 1) {
        return 0;
    }
    /* cmp/gt r1,r5 with r1 = 3 / bt -> return 0 */
    if (param_2 > 3) {
        return 0;
    }
    /* mov.l @r4,r2 / tst r3,r2 with r3 = 0x00020000 / bt -> return 0 */
    r2 = rd32(param_1);
    if ((r2 & 0x00020000u) == 0) {
        return 0;
    }
    /* mov.l @(0x54,r4),r4 ; r0 = (r5 - 1) << 2 ; delay slot: r0 = @(r0,r4) */
    r4 = rd32(param_1 + 0x54u);
    return rd32(r4 + (u32)(param_2 - 1) * 4u);
}
