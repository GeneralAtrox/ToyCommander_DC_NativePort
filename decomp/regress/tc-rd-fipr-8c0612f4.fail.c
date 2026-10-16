/* BROKEN CONTROL: the dot product is computed in double and rounded once, as the x87 build of sh4_fipr did. */
#include "tc_rt.h"

void fn_8c0612f4(u32 param_1, u32 param_2)
{
    f32 v[4];
    f32 fr3;

    /* fmov.s @r5+,fr0 / fldi0 fr3 / fmov.s @r5+,fr1 / fmov.s @r5,fr2 */
    v[0] = rdf32(param_2);
    v[1] = rdf32(param_2 + 4);
    v[2] = rdf32(param_2 + 8);
    v[3] = 0.0f;

    /* fipr fv0,fv0: fr3 = dot(fv0, fv0) */
    fr3 = (f32)((double)v[0] * v[0] + (double)v[1] * v[1] + (double)v[2] * v[2]);

    /* fsrra fr3 */
    fr3 = sh4_fsrra(fr3);

    /* fmul fr3,fr0 / fmul fr3,fr1 / fmul fr3,fr2 */
    v[0] = v[0] * fr3;
    v[1] = v[1] * fr3;
    v[2] = v[2] * fr3;

    /* fmov.s fr0,@r0 / fmov.s fr1,@r4 / fmov.s fr2,@r1 */
    wrf32(param_1, v[0]);
    wrf32(param_1 + 4, v[1]);
    wrf32(param_1 + 8, v[2]);
}
