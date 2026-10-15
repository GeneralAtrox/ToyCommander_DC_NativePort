#include "tc_rt.h"

void fn_8c08f184(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    /* mov #0x4,r0 ; fldi0 fr3 ; fmov.s fr3,@r4 : +0.0f stored at r4 */
    wr32(param_4, 0);
    /* fmov fr4,@(r0,r4) : fr4 bits at r4+4 (fmov is a bit move, no arithmetic) */
    wr32(param_4 + 4, param_1);
    /* mov #0x8,r0 ; fmov fr5,@(r0,r4) */
    wr32(param_4 + 8, param_2);
    /* mov #0xc,r0 ; rts ; _fmov fr6,@(r0,r4) */
    wr32(param_4 + 12, param_3);
}
