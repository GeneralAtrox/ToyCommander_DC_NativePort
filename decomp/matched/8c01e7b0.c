#include "tc_rt.h"

u32 fn_8c01e7b0(u32 param_2)
{
    TcArgs args = {0};
    u32 r0_first;
    f32 fr0_second;

    /* sts.l PR,@-r15 is not reproduced: PR is not readable through tc_rt.h */
    /* add #-8,r15; mov.l r4,@r15 */
    wr32(0x8cffdff4, param_2);
    /* jsr @r3 (8c01ca2c), r4 unchanged by the delay slot */
    args.r[0] = param_2;
    r0_first = tc_call(0x8c01ca2c, &args);
    /* mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8, r0_first);
    /* jsr @r3 (8c01c0e8), r4 = @r15 */
    fr0_second = tc_callf(0x8c01c0e8, &args);
    /* fmov fr0,fr4; jsr @r3 (8c021676), r4 = @(0x4,r15) */
    args.r[0] = r0_first;
    args.fr[0] = fr0_second;
    (void)tc_call(0x8c021676, &args);
    /* mov #0x0,r0 in the rts delay slot */
    return 0;
}
