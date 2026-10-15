#include "tc_rt.h"

u32 fn_8c01d9e2(u32 param_1)
{
    TcArgs args = {0};
    u32 sp;
    u32 first;
    u32 second;

    /* sts.l PR,@-r15 is not modelled: the entry PR value is not visible here. */
    /* add #-0x8,r15: r15 = 0x8cffe000 - 4 - 8 */
    sp = 0x8cffe000u - 12u;
    wr32(sp, param_1);                      /* mov.l r4,@r15 */
    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);     /* bsr 0x8c01ca2c */
    wr32(sp + 4u, first);                   /* mov.l r0,@(0x4,r15) */
    args.r[0] = rd32(sp);                   /* mov.l @r15,r4 */
    second = tc_call(0x8c01ca2c, &args);    /* bsr 0x8c01ca2c */
    args.r[0] = rd32(sp + 4u);              /* mov.l @(0x4,r15),r4 */
    args.r[1] = second;                     /* mov r0,r5 */
    (void)tc_call(0x8c01fc18, &args);       /* jsr @r3 (0x8c01fc18) */
    return 0;                               /* mov #0x0,r0 */
}
