#include "tc_rt.h"

u32 fn_8c01d79a(u32 param_2)
{
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    TcArgs b = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 uVar1;
    f32 fr0;

    /* sts.l PR,@-r15 / add #-8,r15 / mov.l r4,@r15 (delay slot of bsr) */
    wr32(0x8cffdff4, param_2);

    /* bsr 0x8c01ca2c with r4 = param_2 */
    a.r[0] = param_2;
    uVar1 = tc_call(0x8c01ca2c, &a);

    /* mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8, uVar1);

    /* jsr 0x8c01c0e8 with r4 = param_2; fr0 after the call is read by fmov fr0,fr4 */
    a.r[0] = param_2;
    fr0 = tc_callf(0x8c01c0e8, &a);

    /* fmov fr0,fr4; jsr 0x8c01f144 with r4 = saved ca2c result, fr4 = fr0 */
    b.r[0] = uVar1;
    b.fr[0] = fr0;
    (void)tc_call(0x8c01f144, &b);

    /* mov #0x0,r0 (delay slot of rts) */
    return 0;
}
