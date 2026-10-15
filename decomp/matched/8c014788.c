#include "tc_rt.h"

void fn_8c014788(s32 param_1)
{
    u32 r4 = (u32)param_1;
    f32 fr4;

    /* mov #0x8,r0 ; fldi0 fr4 ; fmov fr4,@(r0,r4) */
    fr4 = 0.0f;
    wrf32(r4 + 0x8, fr4);
    /* mov #0xc,r0 ; fmov fr4,@(r0,r4) */
    wrf32(r4 + 0xc, fr4);
    /* mov #0x0,r5 ; mov #0x10,r0 ; fmov fr4,@(r0,r4) */
    wrf32(r4 + 0x10, fr4);
    /* mov.l r5,@(0x14,r4) */
    wr32(r4 + 0x14, 0);
    /* rts ; _mov.l r5,@(0x18,r4) (delay slot, executes before return) */
    wr32(r4 + 0x18, 0);
}
