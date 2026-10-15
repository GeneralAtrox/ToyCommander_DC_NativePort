#include "tc_rt.h"

u32 fn_8c01da3c(u32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 a;
    u32 b;

    /* sts.l PR,@-r15 ; add #-0x8,r15 : frame at 0x8cffdff4..0x8cffdffc */
    /* mov.l r4,@r15 (delay slot of the first jsr) */
    wr32(0x8cffdff4u, param_1);
    args.r[0] = param_1;
    a = tc_call(0x8c01ca2cu, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8u, a);

    /* mov.l @r15,r4 (delay slot of the second jsr) */
    args.r[0] = rd32(0x8cffdff4u);
    b = tc_call(0x8c01ca2cu, &args);

    /* mov r0,r5 ; mov.l @(0x4,r15),r4 (delay slot of the third jsr) */
    args.r[0] = rd32(0x8cffdff8u);
    args.r[1] = b;
    (void)tc_call(0x8c01fe24u, &args);

    /* add #0x8,r15 ; lds.l @r15+,PR ; rts ; mov #0x0,r0 */
    return 0;
}
