#include "tc_rt.h"

f32 fn_8c06129c(u32 param_r4)
{
    u32 r4 = param_r4;
    f32 fr2;
    f32 fr1;
    f32 fr0;
    f32 fr3;
    f32 v[4];

    fr2 = rdf32(r4);              /* fmov.s @r4+,fr2 */
    r4 += 4;
    fr3 = 0.0f;                   /* fldi0 fr3 */
    fr1 = rdf32(r4);              /* fmov.s @r4+,fr1 */
    r4 += 4;
    sh4_set_fr(14, sh4_fr(14) - fr2); /* fsub fr2,fr14 */
    fr0 = rdf32(r4);              /* fmov.s @r4,fr0 */
    sh4_set_fr(13, sh4_fr(13) - fr1); /* fsub fr1,fr13 */
    sh4_set_fr(12, sh4_fr(12) - fr0); /* fsub fr0,fr12 */

    v[0] = fr0;
    v[1] = fr1;
    v[2] = fr2;
    v[3] = fr3;
    fr3 = sh4_fipr(v, v);         /* fipr fv0,fv0 */

    return fr3;                   /* rts; _fmov fr3,fr0 */
}
