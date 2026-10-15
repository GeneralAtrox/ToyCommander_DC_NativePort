#include "tc_rt.h"

u32 fn_8c01db0c(u32 param_2)
{
    TcArgs args = {0};
    u32 r0_call1;
    f32 fr0_call2;

    /* sts.l PR,@-r15 and add #-0x8,r15: r15 = 0x8cffdff4. The saved PR is not visible from C. */
    wr32(0x8cffdff4u, param_2);             /* mov.l r4,@r15 */
    args.r[0] = param_2;
    r0_call1 = tc_call(0x8c01ca2c, &args);  /* jsr @r3: 8c01ca2c(r4) */
    wr32(0x8cffdff8u, r0_call1);            /* mov.l r0,@(0x4,r15) */

    args.r[0] = param_2;                    /* mov.l @r15,r4 */
    fr0_call2 = tc_callf(0x8c01c0e8, &args); /* jsr @r3: 8c01c0e8(r4), fr0 used by fmov below */

    args.r[0] = r0_call1;                   /* mov.l @(0x4,r15),r4 */
    args.fr[0] = fr0_call2;                 /* fmov fr0,fr4 */
    (void)tc_call(0x8c020d1c, &args);       /* jsr @r3: 8c020d1c(r4, fr4) */

    /* add #0x8,r15; lds.l @r15+,PR; mov #0x0,r0 */
    return 0;
}
