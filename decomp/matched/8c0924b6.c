#include "tc_rt.h"

u32 fn_8c0924b6(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r4 = param_1;
    u32 r5 = param_2;
    u32 r6 = param_3;
    u32 r7;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    fr8 = rdf32(r5);            /* fmov.s @r5+,fr8 */
    r5 += 4;
    r7 = r4;                    /* mov r4,r7 */
    fr7 = rdf32(r6);            /* fmov.s @r6+,fr7 */
    r6 += 4;
    r7 = r7 + 8;                /* add #0x8,r7 */
    fr9 = rdf32(r5);            /* fmov.s @r5+,fr9 */
    r5 += 4;
    fr6 = rdf32(r6);            /* fmov.s @r6+,fr6 */
    r6 += 4;
    fr8 = fr8 + fr7;            /* fadd fr7,fr8 */
    fr5 = rdf32(r5);            /* fmov.s @r5,fr5 */
    fr4 = rdf32(r6);            /* fmov.s @r6,fr4 */
    fr9 = fr9 + fr6;            /* fadd fr6,fr9 */
    fr5 = fr5 + fr4;            /* fadd fr4,fr5 */
    wrf32(r7, fr5);             /* fmov.s fr5,@r7 */
    r7 -= 4;
    wrf32(r7, fr9);             /* fmov.s fr9,@-r7 */
    wrf32(r4, fr8);             /* fmov.s fr8,@r4 */
    return r4;                  /* rts; mov r4,r0 */
}
