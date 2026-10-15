#include "tc_rt.h"

f32 fn_8c061270(u32 param_r4)
{
    f32 a[4];
    f32 b[4];

    b[2] = rdf32(param_r4);            /* fmov.s @r4+,fr2 */
    b[3] = 0.0f;                       /* fldi0 fr3 */
    b[1] = rdf32(param_r4 + 4u);       /* fmov.s @r4+,fr1 */
    sh4_set_fr(15, 0.0f);              /* fldi0 fr15 */
    b[0] = rdf32(param_r4 + 8u);       /* fmov.s @r4,fr0 */

    /* fipr fv12,fv0: fr15 was just zeroed, fr3 is the destination (zero before fipr) */
    a[0] = sh4_fr(12);
    a[1] = sh4_fr(13);
    a[2] = sh4_fr(14);
    a[3] = 0.0f;

    /* rts with delay slot fmov fr3,fr0: the fipr result is returned in fr0 */
    return sh4_fipr(a, b);
}
