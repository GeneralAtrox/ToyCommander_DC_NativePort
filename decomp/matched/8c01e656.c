#include "tc_rt.h"

u32 fn_8c01e656(u32 param_1)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 uVar1;
    u32 uVar2;

    /* sts.l PR,@-r15 is not modelled: PR (the caller's return address) is not visible here. */
    /* add #-0x8,r15: r15 = 0x8cffe000 - 0xc = 0x8cffdff4 */
    wr32(0x8cffdff4u, param_1);                 /* mov.l r4,@r15 */
    args.r[0] = param_1;
    uVar1 = tc_call(0x8c01ca2c, &args);         /* jsr @r3 -> 8c01ca2c(param_1) */
    wr32(0x8cffdff8u, uVar1);                   /* mov.l r0,@(0x4,r15) */

    args.r[0] = rd32(0x8cffdff4u);              /* _mov.l @r15,r4 */
    uVar2 = tc_call(0x8c01ca2c, &args);         /* jsr @r3 -> 8c01ca2c(param_1) */

    args.r[0] = rd32(0x8cffdff8u);              /* _mov.l @(0x4,r15),r4 */
    args.r[1] = uVar2;                          /* mov r0,r5 */
    tc_call(0x8c024080, &args);                 /* jsr @r3 -> 8c024080(uVar1, uVar2) */

    return 0;                                   /* mov #0x0,r0 */
}
