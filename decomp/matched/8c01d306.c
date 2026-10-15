#include "tc_rt.h"

u32 fn_8c01d306(u32 param_1)
{
    TcArgs a = {0};
    u32 frame;
    u32 ret1;
    u32 ret2;

    /* r15 after sts.l PR,@-r15 (-4) and add #-0x8,r15 (-8) */
    frame = 0x8cffe000u - 0xcu;

    /* mov.l r4,@r15 (the sts.l PR store is not reproduced: PR is not readable here) */
    wr32(frame, param_1);

    /* bsr 0x8c01ca2c, r4 still holds param_1 */
    a.r[0] = param_1;
    ret1 = tc_call(0x8c01ca2c, &a);

    /* mov.l r0,@(0x4,r15) */
    wr32(frame + 4u, ret1);

    /* bsr 0x8c01ca2c, r4 reloaded from @r15 */
    a.r[0] = rd32(frame);
    ret2 = tc_call(0x8c01ca2c, &a);

    /* jsr @r3 with r3 = 0x8c020aa2, r4 = @(0x4,r15), r5 = r0 */
    a.r[0] = rd32(frame + 4u);
    a.r[1] = ret2;
    (void)tc_call(0x8c020aa2, &a);

    return 0;
}
