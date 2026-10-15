#include "tc_rt.h"

u32 fn_8c01e8dc(u32 param_1)
{
    TcArgs args = {0};
    u32 sp;
    u32 uVar1;
    u32 uVar2;

    /* sts.l PR,@-r15 and add #-0x8,r15. The PR slot at sp+4 is overwritten by the
       mov.l r0,@(0x4,r15) below, and PR is not visible to this code, so it is not stored. */
    sp = 0x8cffe000u - 8u;

    /* mov.l r4,@r15 (delay slot of the first jsr) */
    wr32(sp, param_1);

    /* jsr @r3 -> 0x8c01ca2c, r4 = param_1 */
    args.r[0] = param_1;
    args.s[0] = param_1;
    uVar1 = tc_call(0x8c01ca2cu, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(sp + 4u, uVar1);

    /* jsr @r3 -> 0x8c01ca2c, r4 = [r15] */
    args.r[0] = rd32(sp);
    args.s[0] = rd32(sp);
    args.s[1] = rd32(sp + 4u);
    uVar2 = tc_call(0x8c01ca2cu, &args);

    /* mov r0,r5 ; jsr @r3 -> 0x8c01fb80, r4 = [r15+4], r5 = second result */
    args.r[0] = rd32(sp + 4u);
    args.r[1] = uVar2;
    args.s[0] = rd32(sp);
    args.s[1] = rd32(sp + 4u);
    (void)tc_call(0x8c01fb80u, &args);

    /* add #0x8,r15 ; lds.l @r15+,PR ; rts ; mov #0x0,r0 */
    return 0;
}
