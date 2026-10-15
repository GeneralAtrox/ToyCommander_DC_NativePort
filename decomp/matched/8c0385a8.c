#include "tc_rt.h"

u32 fn_8c0385a8(u32 param_r4, u32 param_r5, f32 param_fr4)
{
    f32 fr6;
    f32 fr7;
    f32 fr5;
    u32 r6;

    /* fmov.s @r5+,fr6 ; mov r4,r6 ; add #0x8,r6 ; fmov.s @r5+,fr7 */
    fr6 = rdf32(param_r5);
    r6 = param_r4 + 8;
    fr7 = rdf32(param_r5 + 4);

    /* fmul fr4,fr6 ; fmov.s @r5,fr5 ; fmul fr4,fr7 ; fmul fr4,fr5 */
    fr6 = fr6 * param_fr4;
    fr5 = rdf32(param_r5 + 8);
    fr7 = fr7 * param_fr4;
    fr5 = fr5 * param_fr4;

    /* fmov.s fr5,@r6 ; fmov.s fr7,@-r6 ; fmov.s fr6,@r4 ; rts ; mov r4,r0 */
    wrf32(r6, fr5);
    r6 = r6 - 4;
    wrf32(r6, fr7);
    wrf32(param_r4, fr6);
    return param_r4;
}
