#include "tc_rt.h"

u32 fn_8c01d916(u32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 sp;
    u32 r0_first;
    u32 r0_second;

    /* sts.l PR,@-r15 is not modelled: PR is not visible to C code.
       add #-0x8,r15 */
    sp = 0x8cffe000u - 4u - 8u;

    /* bsr 0x8c01ca2c, with mov.l r4,@r15 in the delay slot */
    wr32(sp, param_1);
    args.r[0] = param_1;
    r0_first = tc_call(0x8c01ca2c, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(sp + 4u, r0_first);

    /* bsr 0x8c01ca2c, with mov.l @r15,r4 in the delay slot */
    args.r[0] = rd32(sp);
    r0_second = tc_call(0x8c01ca2c, &args);

    /* jsr @r3 (r3 = 0x8c021b68), r4 = saved r0_first, r5 = r0_second */
    args.r[0] = rd32(sp + 4u);
    args.r[1] = r0_second;
    (void)tc_call(0x8c021b68, &args);

    /* mov #0x0,r0 ; rts */
    return 0;
}
