#include "tc_rt.h"

u32 fn_8c092536(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r4 = param_1;
    u32 r5 = param_2;
    u32 r6 = param_3;
    u32 r7;
    f32 fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10;

    fr6 = rdf32(r6);          /* fmov.s @r6+,fr6 */
    r6 += 4;
    r7 = r4;                  /* mov r4,r7 */
    fr9 = rdf32(r5);          /* fmov.s @r5+,fr9 */
    r5 += 4;
    r7 += 8;                  /* add #0x8,r7 */
    fr7 = rdf32(r6);          /* fmov.s @r6+,fr7 */
    r6 += 4;
    fr10 = rdf32(r5);         /* fmov.s @r5+,fr10 */
    r5 += 4;
    fr4 = rdf32(r6);          /* fmov.s @r6,fr4 */
    fr3 = fr10;               /* fmov fr10,fr3 */
    fr10 = fr10 * fr6;        /* fmul fr6,fr10 */
    fr3 = fr3 * fr4;          /* fmul fr4,fr3 */
    fr5 = rdf32(r5);          /* fmov.s @r5,fr5 */
    fr2 = fr5;                /* fmov fr5,fr2 */
    fr5 = fr5 * fr6;          /* fmul fr6,fr5 */
    fr2 = fr2 * fr7;          /* fmul fr7,fr2 */
    fr8 = fr3;                /* fmov fr3,fr8 */
    fr3 = fr9;                /* fmov fr9,fr3 */
    fr9 = fr9 * fr7;          /* fmul fr7,fr9 */
    fr3 = fr3 * fr4;          /* fmul fr4,fr3 */
    fr8 = fr8 - fr2;          /* fsub fr2,fr8 */
    fr4 = fr9;                /* fmov fr9,fr4 */
    fr4 = fr4 - fr10;         /* fsub fr10,fr4 */
    fr5 = fr5 - fr3;          /* fsub fr3,fr5 */
    wrf32(r7, fr4);           /* fmov.s fr4,@r7 */
    r7 -= 4;
    wrf32(r7, fr5);           /* fmov.s fr5,@-r7 */
    wrf32(r4, fr8);           /* fmov.s fr8,@r4 */
    return r4;                /* rts; mov r4,r0 */
}
