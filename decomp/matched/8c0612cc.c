#include "tc_rt.h"

f32 fn_8c0612cc(u32 param_r4, u32 param_r5)
{
    f32 fv4[4];
    f32 fv0[4];

    /* fmov.s @r5+,fr4 / fldi0 fr7 / fmov.s @r5+,fr5 / fmov.s @r5,fr6 */
    fv4[0] = rdf32(param_r5);
    fv4[1] = rdf32(param_r5 + 4u);
    fv4[2] = rdf32(param_r5 + 8u);
    fv4[3] = 0.0f;

    /* fmov.s @r4+,fr0 / fldi0 fr3 / fmov.s @r4+,fr1 / fmov.s @r4,fr2 */
    fv0[0] = rdf32(param_r4);
    fv0[1] = rdf32(param_r4 + 4u);
    fv0[2] = rdf32(param_r4 + 8u);
    fv0[3] = 0.0f;

    /* fipr fv4,fv0 result lands in fr3; fmov fr3,fr0 in the rts delay slot */
    return sh4_fipr(fv4, fv0);
}
