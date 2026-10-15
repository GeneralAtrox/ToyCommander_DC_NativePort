#include "tc_rt.h"

u32 fn_8c01e482(u32 param_1)
{
    TcArgs args = { 0 };
    u32 sp;
    u32 result1;
    u32 result2;

    /* sts.l PR,@-r15 is not reproduced: PR is not reachable through the runtime API.
     * sp = 0x8cffe000 - 4 (PR slot) - 8 (add #-0x8,r15). */
    sp = 0x8cffe000u - 0x0cu;

    /* mov.l r4,@r15 (delay slot of the first jsr) */
    wr32(sp, param_1);

    args.r[0] = param_1;
    result1 = tc_call(0x8c01ca2c, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(sp + 0x4u, result1);

    /* mov.l @r15,r4 (delay slot of the second jsr) */
    args.r[0] = rd32(sp);
    result2 = tc_call(0x8c01ca2c, &args);

    /* mov r0,r5 ; mov.l @(0x4,r15),r4 (delay slot of the third jsr) */
    args.r[0] = rd32(sp + 0x4u);
    args.r[1] = result2;
    (void)tc_call(0x8c020e52, &args);

    /* add #0x8,r15 ; lds.l @r15+,PR ; rts ; mov #0x0,r0 */
    return 0u;
}
