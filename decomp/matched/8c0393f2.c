#include "tc_rt.h"

u32 fn_8c0393f2(u32 param_1, s32 param_2)
{
    u32 r0;
    u32 r4 = param_1;
    s32 r5 = param_2;

    /* tst r4,r4 / bt -> return 0 */
    if (r4 == 0) {
        return 0;
    }
    /* cmp/ge r2,r5 with r2 = 1 / bf -> return 0 */
    if (!(r5 >= 1)) {
        return 0;
    }
    /* cmp/gt r1,r5 with r1 = 3 / bt -> return 0 */
    if (r5 > 3) {
        return 0;
    }
    /* mov.l @r4,r0 / tst #0x2,r0 / bt -> return 0 */
    r0 = rd32(r4);
    if ((r0 & 0x2u) == 0) {
        return 0;
    }
    /* mov.l @(0x8,r4),r4 / (r5 - 1) << 2 / mov.l @(r0,r4),r0 */
    r4 = rd32(r4 + 0x8u);
    r0 = (u32)(r5 - 1);
    r0 = r0 << 2;
    r0 = rd32(r4 + r0);
    return r0;
}
