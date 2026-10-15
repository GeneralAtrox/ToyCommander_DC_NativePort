#include "tc_rt.h"

u32 fn_8c01d854(u32 param_2)
{
    TcArgs args = { { 0 } };
    /* r15 at entry is 0x8cffe000; sts.l PR,@-r15 and add #-8,r15 leave r15 at entry-12 */
    u32 sp = 0x8cffe000u - 12u;
    u32 r0;
    f32 fr0;

    wr32(sp, param_2);                    /* mov.l r4,@r15 */
    args.r[0] = param_2;
    r0 = tc_call(0x8c01ca2c, &args);      /* bsr 0x8c01ca2c, r4 = param_2 */
    wr32(sp + 4u, r0);                    /* mov.l r0,@(0x4,r15) */

    args.r[0] = rd32(sp);                 /* mov.l @r15,r4 */
    fr0 = tc_callf(0x8c01c0e8, &args);    /* jsr @r3 -> 0x8c01c0e8 */

    args.fr[0] = fr0;                     /* fmov fr0,fr4 */
    args.r[0] = rd32(sp + 4u);            /* mov.l @(0x4,r15),r4 */
    tc_call(0x8c01f722, &args);           /* jsr @r3 -> 0x8c01f722 */

    return 0;                             /* mov #0x0,r0 in rts delay slot */
}
