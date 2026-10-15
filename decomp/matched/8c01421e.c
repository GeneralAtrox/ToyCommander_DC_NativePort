#include "tc_rt.h"

void fn_8c01421e(s32 param_r5)
{
    TcArgs args = {0};

    /* mov.w 0x8c014236,r0 : r0 = 0x88 */
    /* _mov.l @(r0,r5),r4  : r4 = *(u32 *)(r5 + 0x88), in the delay slot of bra */
    args.r[0] = rd32((u32)param_r5 + 0x88u);

    /* bra 0x8c013850 : tail call, r0 is discarded by this void function */
    (void)tc_call(0x8c013850u, &args);
}
