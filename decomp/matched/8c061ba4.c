#include "tc_rt.h"

f32 fn_8c061ba4(void)
{
    f32 result;

    /* fschg: SZ = 1, so the fmov pairs below move 64-bit register pairs */
    sh4_fschg();
    /* fmov fr1,fr0: fr0 = xf0, fr1 = xf1 */
    sh4_set_fr(0, sh4_xf(0));
    sh4_set_fr(1, sh4_xf(1));
    /* fmov fr3,fr2: fr2 = xf2, fr3 = xf3 */
    sh4_set_fr(2, sh4_xf(2));
    sh4_set_fr(3, sh4_xf(3));
    /* fschg: SZ = 0 again */
    sh4_fschg();
    /* fldi0 fr3 */
    sh4_set_fr(3, 0.0f);
    /* fipr fv0,fv0: fr3 = fr0*fr0 + fr1*fr1 + fr2*fr2 + fr3*fr3 */
    sh4_fipr_fv(0, 0);
    /* rts, delay slot: fmov fr3,fr0 */
    result = sh4_fr(3);
    sh4_set_fr(0, result);
    return result;
}
