#include "tc_rt.h"

u32 fn_8c01160c(u32 param_r4, u32 param_r5, f32 param_fr4)
{
    u32 r4 = param_r4;
    u32 r5 = param_r5;
    f32 fr4 = param_fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    u32 r6;

    /* fmov.s @r5+,fr6 */
    fr6 = rdf32(r5);
    r5 += 4;
    /* mov r4,r6 */
    r6 = r4;
    /* add #0x8,r6 */
    r6 += 8;
    /* fmov.s @r5+,fr7 */
    fr7 = rdf32(r5);
    r5 += 4;
    /* fmul fr4,fr6 */
    fr6 = fr6 * fr4;
    /* fmov.s @r5,fr5 */
    fr5 = rdf32(r5);
    /* fmul fr4,fr7 */
    fr7 = fr7 * fr4;
    /* fmul fr4,fr5 */
    fr5 = fr5 * fr4;
    /* fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* fmov.s fr7,@-r6 */
    r6 -= 4;
    wrf32(r6, fr7);
    /* fmov.s fr6,@r4 */
    wrf32(r4, fr6);
    /* rts; mov r4,r0 */
    return r4;
}
