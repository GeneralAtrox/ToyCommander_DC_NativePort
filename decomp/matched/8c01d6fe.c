#include "tc_rt.h"

u32 fn_8c01d6fe(u32 param_1)
{
    TcArgs args = {0};
    u32 frame;
    u32 uVar1;
    u32 uVar2;

    /* sts.l PR,@-r15 is not reproduced: PR (the caller's return address) is not
     * reachable through tc_rt.h. Then add #-8,r15: r15 = 0x8cffe000 - 4 - 8. */
    frame = 0x8cffdff4u;

    /* bsr 0x8c01ca2c, delay slot mov.l r4,@r15 */
    wr32(frame, param_1);
    args.r[0] = param_1;
    uVar1 = tc_call(0x8c01ca2c, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(frame + 4, uVar1);

    /* bsr 0x8c01ca2c, delay slot mov.l @r15,r4 */
    args.r[0] = rd32(frame);
    uVar2 = tc_call(0x8c01ca2c, &args);

    /* mov r0,r5; jsr @r3 (0x8c01ee14), delay slot mov.l @(0x4,r15),r4 */
    args.r[0] = rd32(frame + 4);
    args.r[1] = uVar2;
    (void)tc_call(0x8c01ee14, &args);

    /* lds.l @r15+,PR is not reproduced (see above). rts with delay slot mov #0,r0 */
    return 0;
}
