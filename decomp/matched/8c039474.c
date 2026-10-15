#include "tc_rt.h"

s32 fn_8c039474(u32 param_1, s32 param_2)
{
    u32 r2;
    u32 r5;

    /* tst r4,r4 / bt: null pointer returns 0 */
    if (param_1 == 0u) {
        return 0;
    }
    /* cmp/ge r2,r5 with r2 = 1 / bf: count < 1 returns 0 */
    if (param_2 < 1) {
        return 0;
    }
    /* cmp/gt r1,r5 with r1 = 3 / bt: count > 3 returns 0 */
    if (param_2 > 3) {
        return 0;
    }
    /* mov.l @r4,r2 / tst 0x200000 / bt: flag bit clear returns 0 */
    r2 = rd32(param_1);
    if ((r2 & 0x00200000u) == 0u) {
        return 0;
    }
    /* r5 = (count - 1) * 3, then * 4 (shll2) gives (count - 1) * 12 */
    r5 = (u32)param_2 - 1u;
    r2 = r5;
    r5 = r5 << 1;
    r5 = r5 + r2;
    r5 = r5 << 2;
    /* mov.l @(0x58,r4),r4 then add r5,r4; delay-slot mov r4,r0 returns the sum */
    return (s32)(rd32(param_1 + 0x58u) + r5);
}
