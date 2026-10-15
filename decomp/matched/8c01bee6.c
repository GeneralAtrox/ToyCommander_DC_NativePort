#include "tc_rt.h"

f32 fn_8c01bee6(u32 param_r4)
{
    TcArgs args = { 0 };
    u32 first;
    u32 second;
    u32 third;

    /* sts.l PR,@-r15 then add #-0x8,r15: r15 = 0x8cffdff4 */
    /* mov.l r4,@r15 */
    wr32(0x8cffdff4u, param_r4);

    /* bsr 0x8c01ca2c, r4 = param */
    args.r[0] = param_r4;
    first = tc_call(0x8c01ca2cu, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8u, first);

    /* bsr 0x8c01ca2c, r4 = @r15 */
    args.r[0] = rd32(0x8cffdff4u);
    second = tc_call(0x8c01ca2cu, &args);

    /* mov r0,r5; jsr @r3 (0x8c0268ca), r4 = @(0x4,r15) */
    args.r[0] = rd32(0x8cffdff8u);
    args.r[1] = second;
    third = tc_call(0x8c0268cau, &args);

    /* fmov.s @r0,fr0 */
    return rdf32(third);
}
