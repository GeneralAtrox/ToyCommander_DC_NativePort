#include "tc_rt.h"

u32 fn_8c06eb38(u32 param_1)
{
    u32 r4;
    u32 r12 = param_1;
    u32 r13;
    u32 r3;
    u32 r2;

    /* mov.l r12,@-r15 */
    wr32(0x8cffdff8, r12);

    /* mov.l @(0x18,r12),r3 ; tst r3,r3 ; bt/s -> end
       delay slot "mov #0,r4" executes whether or not the branch is taken */
    r3 = rd32(r12 + 0x18);
    r4 = 0;
    if (r3 == 0) {
        return r4;
    }

    /* mov.l @(0x4,r12),r2 ; cmp/eq #0x100 ; bf -> end */
    r2 = rd32(r12 + 0x4);
    if (r2 != 0x100) {
        return r4;
    }

    /* mov.l @r12,r13 ; tst r13,r13 ; bt/s -> end */
    r13 = rd32(r12);
    if (r13 == 0) {
        return r4;
    }

    /* loop: mov.l @r13,r13 ; tst r13,r13 ; bf loop */
    do {
        r13 = rd32(r13);
    } while (r13 != 0);

    return r4;
}
