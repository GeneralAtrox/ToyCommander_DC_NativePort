#include "tc_rt.h"

u32 fn_8c07e462(u32 param_r4, u32 param_r5, f32 param_fr4)
{
    u32 r4 = param_r4;
    u32 r5 = param_r5;
    u32 r6;
    f32 fr4 = param_fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    /* 8c07e462  fmov.s @r5+,fr6 */
    fr6 = rdf32(r5);
    r5 = r5 + 4;
    /* 8c07e464  mov r4,r6 */
    r6 = r4;
    /* 8c07e466  add #0x8,r6 */
    r6 = r6 + 8;
    /* 8c07e468  fmov.s @r5+,fr7 */
    fr7 = rdf32(r5);
    r5 = r5 + 4;
    /* 8c07e46a  fmul fr4,fr6 */
    fr6 = fr6 * fr4;
    /* 8c07e46c  fmov.s @r5,fr5 */
    fr5 = rdf32(r5);
    /* 8c07e46e  fmul fr4,fr7 */
    fr7 = fr7 * fr4;
    /* 8c07e470  fmul fr4,fr5 */
    fr5 = fr5 * fr4;
    /* 8c07e472  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c07e474  fmov.s fr7,@-r6 */
    r6 = r6 - 4;
    wrf32(r6, fr7);
    /* 8c07e476  fmov.s fr6,@r4 */
    wrf32(r4, fr6);
    /* 8c07e478  rts / 8c07e47a  _mov r4,r0 */
    return r4;
}
