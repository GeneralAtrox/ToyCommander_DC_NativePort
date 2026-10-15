#include "tc_rt.h"

u32 fn_8c039584(u32 param_1, s32 param_2)
{
    u32 off;

    /* tst r4,r4 / bt: null pointer -> return 0 */
    if (param_1 == 0) {
        return 0;
    }
    /* cmp/ge r2,r5 (r2 = 1) / bf: signed r5 < 1 -> return 0 */
    if (!(param_2 >= 1)) {
        return 0;
    }
    /* cmp/gt r1,r5 (r1 = 3) / bt: signed r5 > 3 -> return 0 */
    if (param_2 > 3) {
        return 0;
    }
    /* mov.l @r4,r2 / tst r3,r2 (r3 = 0x100) / bt: flag bit clear -> return 0 */
    if ((rd32(param_1) & 0x100u) == 0) {
        return 0;
    }
    /* mov.l @(0x28,r4),r4 */
    param_1 = rd32(param_1 + 0x28);
    /* mov r5,r0 / add #-1,r0 / shll2 r0 */
    off = ((u32)(param_2 - 1)) << 2;
    /* rts / _mov.l @(r0,r4),r0 */
    return rd32(param_1 + off);
}
