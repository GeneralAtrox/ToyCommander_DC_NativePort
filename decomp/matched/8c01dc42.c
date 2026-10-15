#include "tc_rt.h"

u32 fn_8c01dc42(u32 param_2)
{
    TcArgs args = {0};
    u32 r1;
    f32 f0;

    /* sts.l PR,@-r15 ; add #-8,r15 : r15 = 0x8cffe000 - 12 = 0x8cffdff4 */
    /* mov.l r4,@r15 (jsr delay slot) */
    wr32(0x8cffdff4u, param_2);

    /* jsr 0x8c01ca2c with r4 = param_2 */
    args.r[0] = param_2;
    r1 = tc_call(0x8c01ca2cu, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8u, r1);

    /* jsr 0x8c01c0e8 with r4 = @r15 (delay slot) */
    args.r[0] = rd32(0x8cffdff4u);
    f0 = tc_callf(0x8c01c0e8u, &args);

    /* fmov fr0,fr4 ; jsr 0x8c022762 with r4 = @(0x4,r15) (delay slot) */
    args.fr[0] = f0;
    args.r[0] = rd32(0x8cffdff8u);
    (void)tc_call(0x8c022762u, &args);

    /* add #8,r15 ; lds.l @r15+,PR ; rts ; mov #0,r0 */
    return 0u;
}
