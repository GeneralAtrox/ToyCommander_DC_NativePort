#include "tc_rt.h"

void fn_8c061bdc(void)
{
    /* fmov fr14,fr2 */
    sh4_set_fr(2, sh4_fr(14));
    /* fmov fr13,fr1 */
    sh4_set_fr(1, sh4_fr(13));
    /* bra 0x8c061bf2; _fmov fr12,fr0 (delay slot runs first) */
    sh4_set_fr(0, sh4_fr(12));
    /* LAB_8c061bf2: fldi1 fr3 */
    sh4_set_fr(3, 1.0f);
    /* ftrv xmtrx,fv0 */
    sh4_ftrv_fv(0);
    /* fschg: SZ = 1, fmov now moves pairs */
    sh4_fschg();
    /* fmov fr0,fr13: xf12 = fr0, xf13 = fr1 */
    sh4_set_xf(12, sh4_fr(0));
    sh4_set_xf(13, sh4_fr(1));
    /* fmov fr2,fr15: xf14 = fr2, xf15 = fr3 */
    sh4_set_xf(14, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));
    /* rts; _fschg (delay slot): SZ = 0 */
    sh4_fschg();
}
