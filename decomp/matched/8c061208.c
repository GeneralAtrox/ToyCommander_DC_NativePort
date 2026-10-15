#include "tc_rt.h"

f32 fn_8c061208(void)
{
    f32 fv12[4];
    f32 r;

    /* fldi0 fr15: fr15 is cleared before fipr reads it, so the 4th element is 0.0f */
    fv12[0] = sh4_fr(12);
    fv12[1] = sh4_fr(13);
    fv12[2] = sh4_fr(14);
    fv12[3] = 0.0f;

    /* fipr fv12,fv12: result goes to fr15 */
    r = sh4_fipr(fv12, fv12);
    sh4_set_fr(15, r);

    /* fmov fr15,fr0 */
    return r;
}
