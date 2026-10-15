#include "tc_rt.h"

u32 fn_8c05a894(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r4 = param_1;
    u32 r5 = param_2;
    u32 r6 = param_3;
    u32 r7;
    f32 fr4, fr5, fr6, fr7, fr8, fr9;

    /* 8c05a894 fmov.s @r5+,fr8 */
    fr8 = rdf32(r5);
    r5 += 4;
    /* 8c05a896 mov r4,r7 */
    r7 = r4;
    /* 8c05a898 fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4;
    /* 8c05a89a add #0x8,r7 */
    r7 += 8;
    /* 8c05a89c fmov.s @r5+,fr9 */
    fr9 = rdf32(r5);
    r5 += 4;
    /* 8c05a89e fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4;
    /* 8c05a8a0 fsub fr7,fr8 */
    fr8 = fr8 - fr7;
    /* 8c05a8a2 fmov.s @r5,fr5 */
    fr5 = rdf32(r5);
    /* 8c05a8a4 fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c05a8a6 fsub fr6,fr9 */
    fr9 = fr9 - fr6;
    /* 8c05a8a8 fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c05a8aa fmov.s fr5,@r7 */
    wrf32(r7, fr5);
    /* 8c05a8ac fmov.s fr9,@-r7 */
    r7 -= 4;
    wrf32(r7, fr9);
    /* 8c05a8ae fmov.s fr8,@r4 */
    wrf32(r4, fr8);
    /* 8c05a8b0 rts; 8c05a8b2 _mov r4,r0 */
    return r4;
}
