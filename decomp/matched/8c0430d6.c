#include "tc_rt.h"

void fn_8c0430d6(s32 param_1)
{
    TcArgs args = {0};
    u32 r3;

    /* add #-0x4,r15 ; r15 = 0x8cffe000 - 4 */
    /* mov.l 0x8c043140,r2 ; r2 = 0x8c0c78a0 */
    /* add #-0x1,r4 ; shll2 r4 */
    /* mov.l @r2,r0 ; mov.l @(r0,r1),r0 (r1 = 0x1c8) ; mov.l @(r0,r4),r3 */
    r3 = rd32(rd32(rd32(0x8c0c78a0u) + 0x1c8u) + (((u32)param_1 - 1u) << 2));

    /* mov.l r3,@r15 */
    wr32(0x8cffdffcu, r3);

    /* mov.l @(r0,r3),r4 (r0 = 0x104) */
    args.r[0] = rd32(r3 + 0x104u);

    /* bra 0x8c04307c ; _add #0x4,r15 */
    (void)tc_call(0x8c04307cu, &args);
}
