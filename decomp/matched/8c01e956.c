#include "tc_rt.h"

u32 fn_8c01e956(u32 param_1)
{
    TcArgs args = { { 0 } };
    u32 first;
    u32 second;

    /* sts.l PR,@-r15 at 0x8cffdffc is not reproduced: PR is not readable here.
     * add #-8,r15 gives a frame at 0x8cffdff4. */

    /* mov.l r4,@r15 (delay slot of the first jsr) */
    wr32(0x8cffdff4, param_1);
    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8, first);

    /* mov.l @r15,r4 (delay slot of the second jsr) */
    args.r[0] = rd32(0x8cffdff4);
    second = tc_call(0x8c01ca2c, &args);

    /* mov r0,r5; mov.l @(0x4,r15),r4 (delay slot of the third jsr) */
    args.r[1] = second;
    args.r[0] = rd32(0x8cffdff8);
    tc_call(0x8c021a88, &args);

    /* add #8,r15; lds.l @r15+,PR; mov #0,r0 (delay slot of rts) */
    return 0;
}
