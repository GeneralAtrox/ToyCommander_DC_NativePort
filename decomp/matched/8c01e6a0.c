#include "tc_rt.h"

u32 fn_8c01e6a0(u32 param_1)
{
    TcArgs args = {0};
    u32 a;
    u32 b;

    /* sts.l PR,@-r15 (r15 = 0x8cffdffc) and add #-0x8,r15 (r15 = 0x8cffdff4).
     * PR is not visible to C, so the saved-PR slot is not written here. */

    /* mov.l r4,@r15 */
    wr32(0x8cffdff4u, param_1);

    /* jsr @r3 -> 8c01ca2c, r4 = param_1 (delay slot) */
    args.r[0] = param_1;
    a = tc_call(0x8c01ca2cu, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8u, a);

    /* jsr @r3 -> 8c01ca2c, r4 = @r15 (delay slot) */
    args.r[0] = rd32(0x8cffdff4u);
    b = tc_call(0x8c01ca2cu, &args);

    /* mov r0,r5; jsr @r3 -> 8c0211f4, r4 = @(0x4,r15) (delay slot) */
    args.r[0] = rd32(0x8cffdff8u);
    args.r[1] = b;
    (void)tc_call(0x8c0211f4u, &args);

    /* add #0x8,r15; lds.l @r15+,PR; rts; mov #0x0,r0 */
    return 0;
}
