#include "tc_rt.h"

void fn_8c0187de(u32 param_1)
{
    u32 r0;
    u32 r5;
    u32 r6;

    /* mov.l 0x8c01885c,r3 ; r3 = 0x8c0c78a0 */
    /* mov.w 0x8c01884e,r0 ; r0 = 0x120 */
    r0 = 0x120;
    r5 = rd32(0x8c0c78a0);          /* mov.l @r3,r5 */
    r6 = rd32(r0 + r5);             /* mov.l @(r0,r5),r6 */

    /* tst r6,r6 ; bt LAB_8c0187ee */
    if (r6 == 0) {
        goto LAB_8c0187ee;
    }
    /* cmp/hs r6,r4 ; bt LAB_8c0187f0 (r4 >= r6 unsigned: skip write) */
    if (param_1 >= r6) {
        return;
    }

LAB_8c0187ee:
    wr32(r0 + r5, param_1);         /* mov.l r4,@(r0,r5) */
    return;
}
