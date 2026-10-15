#include "tc_rt.h"

u32 fn_8c01cd20(u32 param_1, u32 param_r4)
{
    TcArgs args = {0};
    u32 r0;
    u32 r4;
    u32 r5;
    u32 r6;

    /* sts.l PR,@-r15 is not modelled: PR is not visible from C. */
    /* add #-0x4,r15; bsr 0x8c01ca2c with delay slot mov.l r5,@r15 */
    wr32(0x8cffdff8u, param_1);
    args.r[0] = param_r4;
    args.r[1] = param_1;
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov r0,r5; mov.l @r15,r6; mov.l @r3,r4 (delay slot of jsr) */
    r5 = r0;
    r6 = rd32(0x8cffdff8u);
    r4 = rd32(0x8c0a72bcu);

    /* jsr @r2 -> 0x8c042f10, r7 = 1 */
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = 1;
    (void)tc_call(0x8c042f10u, &args);

    /* add #0x4,r15; lds.l @r15+,PR (not modelled); rts with mov #0,r0 in delay slot */
    return 0;
}
