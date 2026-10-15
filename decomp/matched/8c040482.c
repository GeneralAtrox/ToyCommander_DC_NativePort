#include "tc_rt.h"

void fn_8c040482(s32 param_1, u32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r6;

    /* mov #0x64,r0; mov.l @(r0,r4),r6 */
    r6 = rd32(r4 + 0x64);
    /* tst #1 ; bt -> LAB_8c0404a2 (rts) */
    if ((r6 & 1) == 0) {
        return;
    }
    /* mov #2 ; tst ; bf -> LAB_8c0404a2 (rts) */
    if ((r6 & 2) != 0) {
        return;
    }
    /* mov.w #0x10c,r0; mov.l @(r0,r4),r4; add #0x34,r0; mov.l @(r0,r4),r4 */
    r4 = rd32(r4 + 0x10c);
    r4 = rd32(r4 + 0x140);
    /* tst r4,r4 ; bt -> LAB_8c0404a2 (rts) */
    if (r4 == 0) {
        return;
    }
    /* mov.w #0x90,r0; mov.l r5,@(r0,r4) */
    wr32(r4 + 0x90, param_2);
}
