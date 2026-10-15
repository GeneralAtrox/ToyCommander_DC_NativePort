#include "tc_rt.h"

u32 fn_8c01e0fe(u32 param_1)
{
    TcArgs args = {0};
    /* r15 after sts.l PR,@-r15 and add #-0x8,r15 */
    u32 sp = 0x8cffdff4u;

    /* sts.l PR,@-r15 is not modelled: PR is not reachable through tc_rt.h */
    wr32(sp, param_1);                      /* mov.l r4,@r15 (delay slot of first jsr) */
    args.r[0] = param_1;
    u32 r0 = tc_call(0x8c01ca2c, &args);    /* jsr @r3 -> 8c01ca2c */
    wr32(sp + 4u, r0);                      /* mov.l r0,@(0x4,r15) */

    args.r[0] = rd32(sp);                   /* mov.l @r15,r4 (delay slot of second jsr) */
    r0 = tc_call(0x8c01ca2c, &args);        /* jsr @r3 -> 8c01ca2c */

    args.r[0] = rd32(sp + 4u);              /* mov.l @(0x4,r15),r4 (delay slot of third jsr) */
    args.r[1] = r0;                         /* mov r0,r5 */
    (void)tc_call(0x8c0230ae, &args);       /* jsr @r3 -> 8c0230ae */

    return 0;                               /* mov #0x0,r0 */
}
