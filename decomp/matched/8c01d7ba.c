#include "tc_rt.h"

u32 fn_8c01d7ba(u32 param_2)
{
    TcArgs args = {0};
    u32 r0;
    f32 fr0;

    /* sts.l PR,@-r15 (PR is not visible here, so its slot is not written) */
    /* add #-0x8,r15 : r15 = 0x8cffdff4 */
    /* bsr 0x8c01ca2c, delay slot mov.l r4,@r15 */
    wr32(0x8cffdff4, param_2);
    args.r[0] = param_2;
    r0 = tc_call(0x8c01ca2c, &args);
    /* mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8, r0);

    /* jsr @r3 (0x8c01c0e8), delay slot mov.l @r15,r4 */
    args.r[0] = param_2;
    fr0 = tc_callf(0x8c01c0e8, &args);

    /* fmov fr0,fr4 ; jsr @r3 (0x8c01f288), delay slot mov.l @(0x4,r15),r4 */
    args.r[0] = r0;
    args.fr[0] = fr0;
    (void)tc_call(0x8c01f288, &args);

    /* add #0x8,r15 ; lds.l @r15+,PR ; rts ; mov #0x0,r0 */
    return 0;
}
