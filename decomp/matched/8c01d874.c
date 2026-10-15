#include "tc_rt.h"

u32 fn_8c01d874(u32 param_1)
{
    TcArgs a = {0};
    u32 uVar1;
    u32 uVar2;

    /* sts.l PR,@-r15 and add #-8,r15 leave r15 = 0x8cffe000 - 12 (the PR save at 0x8cffdffc is not reproduced) */

    /* bsr 0x8c01ca2c; delay slot: mov.l r4,@r15 */
    wr32(0x8cffdff4, param_1);
    a.r[0] = param_1;
    uVar1 = tc_call(0x8c01ca2c, &a);

    /* mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8, uVar1);

    /* bsr 0x8c01ca2c; delay slot: mov.l @r15,r4 */
    a.r[0] = rd32(0x8cffdff4);
    uVar2 = tc_call(0x8c01ca2c, &a);

    /* jsr @r2 (0x8c033b2c); delay slot: mov.l @r3,r4 with r3 = 0x8c0a72bc */
    a.r[0] = rd32(0x8c0a72bc);
    a.r[1] = rd32(0x8cffdff8);
    a.r[2] = uVar2;
    a.r[3] = 2;
    (void)tc_call(0x8c033b2c, &a);

    /* add #0x8,r15; lds.l @r15+,PR; rts; delay slot: mov #0,r0 */
    return 0;
}
