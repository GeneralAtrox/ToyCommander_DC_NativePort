#include "tc_rt.h"

u32 fn_8c01ea2c(u32 param_1, u32 param_2)
{
    f32 fr8;
    f32 fr6;
    f32 fr9;
    f32 fr7;
    f32 fr4;
    f32 fr5;

    /* mov r4,r6 : r6 = param_1 (walks the destination) */
    /* fmov.s @r5+,fr8 ; fmov.s @r6+,fr6 ; fmov.s @r5+,fr9 ; fmov.s @r6+,fr7 */
    fr8 = rdf32(param_2);
    fr6 = rdf32(param_1);
    fr9 = rdf32(param_2 + 4);
    fr7 = rdf32(param_1 + 4);
    /* fsub fr8,fr6 : fr6 = fr6 - fr8 */
    fr6 = fr6 - fr8;
    /* fmov.s @r5,fr4 ; fmov.s @r6,fr5 */
    fr4 = rdf32(param_2 + 8);
    fr5 = rdf32(param_1 + 8);
    /* fsub fr9,fr7 : fr7 = fr7 - fr9 */
    fr7 = fr7 - fr9;
    /* fsub fr4,fr5 : fr5 = fr5 - fr4 */
    fr5 = fr5 - fr4;
    /* fmov.s fr5,@r6 ; fmov.s fr7,@-r6 ; fmov.s fr6,@r4 */
    wrf32(param_1 + 8, fr5);
    wrf32(param_1 + 4, fr7);
    wrf32(param_1, fr6);
    /* rts ; mov r4,r0 (delay slot) */
    return param_1;
}
