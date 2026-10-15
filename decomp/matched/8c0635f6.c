#include "tc_rt.h"

f32 fn_8c0635f6(f32 param_fr4, u32 param_r4)
{
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr12;
    f32 fr13;
    f32 fr14;
    u32 r4;

    r4 = param_r4;
    fr12 = sh4_fr(12);
    fr13 = sh4_fr(13);
    fr14 = sh4_fr(14);

    /* fmov.s @r4+,fr3 */
    fr3 = rdf32(r4);
    r4 = r4 + 4;

    /* fmov fr4,fr0 */
    fr0 = param_fr4;

    /* fmac fr0,fr3,fr14 */
    fr14 = fr0 * fr3 + fr14;
    sh4_set_fr(14, fr14);

    /* fmov.s @r4+,fr3 */
    fr3 = rdf32(r4);
    r4 = r4 + 4;

    /* fmac fr0,fr3,fr13 */
    fr13 = fr0 * fr3 + fr13;
    sh4_set_fr(13, fr13);

    /* fmov.s @r4,fr2 */
    fr2 = rdf32(r4);

    /* rts; _fmac fr0,fr2,fr12 */
    fr12 = fr0 * fr2 + fr12;
    sh4_set_fr(12, fr12);

    return fr0;
}
