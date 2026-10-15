#include "tc_rt.h"

void fn_8c01aa66(s32 param_r4, f32 param_fr4)
{
    u32 base = (u32)param_r4;
    f32 fr3;
    f32 fr4;

    /* mov.w 0x8c01aab2,r0 -> r0 = 0x124 */
    /* fmov.s @(r0,r4),fr3 */
    fr3 = rdf32(base + 0x124u);
    /* add #0x18,r0 -> r0 = 0x13c */
    /* fmul fr3,fr4 : fr4 = fr4 * fr3 */
    fr4 = param_fr4 * fr3;
    /* rts; delay slot: fmov fr4,@(r0,r4) */
    wrf32(base + 0x13cu, fr4);
}
