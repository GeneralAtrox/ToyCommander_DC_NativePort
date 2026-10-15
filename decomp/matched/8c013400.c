#include "tc_rt.h"

u32 fn_8c013400(u32 param_1, u32 param_2, u32 param_3)
{
    f32 fr6;
    f32 fr7;
    f32 fr4;
    f32 fr3;
    f32 fr2;
    f32 fr5;
    f32 fr8;
    f32 fr9;
    f32 fr10;

    /* loads, in original order: @r6+ (param_3), @r5+ (param_2) */
    fr6 = rdf32(param_3);
    fr9 = rdf32(param_2);
    fr7 = rdf32(param_3 + 4);
    fr10 = rdf32(param_2 + 4);
    fr4 = rdf32(param_3 + 8);
    fr5 = rdf32(param_2 + 8);

    fr3 = fr10;                 /* fmov fr10,fr3 */
    fr10 = fr10 * fr6;          /* fmul fr6,fr10 */
    fr3 = fr3 * fr4;            /* fmul fr4,fr3 */

    fr2 = fr5;                  /* fmov fr5,fr2 */
    fr5 = fr5 * fr6;            /* fmul fr6,fr5 */
    fr2 = fr2 * fr7;            /* fmul fr7,fr2 */

    fr8 = fr3;                  /* fmov fr3,fr8 */
    fr3 = fr9;                  /* fmov fr9,fr3 */
    fr9 = fr9 * fr7;            /* fmul fr7,fr9 */
    fr3 = fr3 * fr4;            /* fmul fr4,fr3 */

    fr8 = fr8 - fr2;            /* fsub fr2,fr8 */
    fr4 = fr9;                  /* fmov fr9,fr4 */
    fr4 = fr4 - fr10;           /* fsub fr10,fr4 */
    fr5 = fr5 - fr3;            /* fsub fr3,fr5 */

    /* stores, in original order */
    wrf32(param_1 + 8, fr4);    /* fmov.s fr4,@r7 (r7 = r4+8) */
    wrf32(param_1 + 4, fr5);    /* fmov.s fr5,@-r7 (r7 = r4+4) */
    wrf32(param_1, fr8);        /* fmov.s fr8,@r4 */

    return param_1;             /* mov r4,r0 (delay slot of rts) */
}
