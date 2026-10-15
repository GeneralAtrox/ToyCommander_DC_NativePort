#include "tc_rt.h"

u32 fn_8c01d834(u32 param_2)
{
    TcArgs args_a = {0};
    TcArgs args_b = {0};
    TcArgs args_c = {0};
    u32 r0_saved;
    f32 fr0;

    /* sts.l PR,@-r15 ; add #-0x8,r15 : frame is at 0x8cffdff4 (PR slot at 0x8cffdffc is not reproduced) */
    /* bsr 0x8c01ca2c, delay slot: mov.l r4,@r15 */
    wr32(0x8cffdff4, param_2);
    args_a.r[0] = param_2;
    r0_saved = tc_call(0x8c01ca2c, &args_a);

    /* mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8, r0_saved);

    /* jsr @r3 = 0x8c01c0e8, delay slot: mov.l @r15,r4 (r4 = param_2) */
    args_b.r[0] = param_2;
    fr0 = tc_callf(0x8c01c0e8, &args_b);

    /* fmov fr0,fr4 ; jsr @r3 = 0x8c01f6cc, delay slot: mov.l @(0x4,r15),r4 */
    args_c.r[0] = r0_saved;
    args_c.fr[0] = fr0;
    (void)tc_call(0x8c01f6cc, &args_c);

    /* add #0x8,r15 ; lds.l @r15+,PR ; rts ; mov #0x0,r0 */
    return 0;
}
