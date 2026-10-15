#include "tc_rt.h"

void fn_8c07557c(u32 param_1)
{
    u32 r4;
    u32 r5;
    u32 r14;
    u32 r7;
    u32 r2;
    u32 r6;
    u32 r0;

    r4 = param_1;
    r14 = sh4_r(14);
    r5 = r14;
    r7 = rd32(r4);
    r4 += 4;
    wr32(r5, r7);
    r5 += 4;
    r2 = rd32(r4);
    r4 += 4;
    wr32(r5, r2);
    r6 = rd32(r4);
    r4 += 4;
    /* tst #8,r7: T = ((r7 & 8) == 0); bt/s taken when T set */
    if ((r7 & 8u) == 0u) {
        /* delay slot: add #4,r5 */
        r5 += 4;
        wr32(r5, r6);
    } else {
        /* delay slot: add #4,r5 */
        r5 += 4;
        r4 = rd32(r4);
        r2 = 0xffffffc0u;
        r6 &= r2;
        r0 = rd32(r4);
        r4 += 4;
        r6 |= r0;
        wr32(r5, r6);
        r5 += 4;
        r6 = rd32(r4);
        wr32(r5, r6);
    }
    sh4_set_r(14, r14 + 0x20u);
}
