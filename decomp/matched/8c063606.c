#include "tc_rt.h"

void fn_8c063606(u32 param_r4)
{
    u32 r4 = param_r4;
    f32 fr3;
    f32 fr12 = sh4_fr(12);
    f32 fr13 = sh4_fr(13);
    f32 fr14 = sh4_fr(14);

    /* fmov.s @r4+,fr3 */
    fr3 = rdf32(r4);
    r4 += 4;
    /* fsub fr3,fr14 */
    fr14 = fr14 - fr3;
    sh4_set_fr(14, fr14);

    /* fmov.s @r4+,fr3 */
    fr3 = rdf32(r4);
    r4 += 4;
    /* fsub fr3,fr13 */
    fr13 = fr13 - fr3;
    sh4_set_fr(13, fr13);

    /* fmov.s @r4,fr3 */
    fr3 = rdf32(r4);
    /* rts; _fsub fr3,fr12 (delay slot) */
    fr12 = fr12 - fr3;
    sh4_set_fr(12, fr12);
}
