#include "tc_rt.h"

u32 fn_8c01e4c6(u32 param_1)
{
    TcArgs args = {0};
    /* r15 after sts.l PR,@-r15 (-4) and add #-0x8,r15 */
    u32 sp = 0x8cffe000u - 4u - 8u;
    u32 r0;

    /* mov.l r4,@r15 is in the delay slot of the first jsr */
    wr32(sp, param_1);
    args.r[0] = param_1;
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(sp + 4u, r0);

    /* _mov.l @r15,r4 in the delay slot of the second jsr */
    args.r[0] = rd32(sp);
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov r0,r5 ; _mov.l @(0x4,r15),r4 */
    args.r[1] = r0;
    args.r[0] = rd32(sp + 4u);
    (void)tc_call(0x8c021010, &args);

    return 0u;
}
