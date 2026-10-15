#include "tc_rt.h"

void fn_8c061438(void)
{
    sh4_fschg();
    /* fmov fr12,fr13 with SZ=1: xf12 = fr12, xf13 = fr13 */
    sh4_set_xf(12, sh4_fr(12));
    sh4_set_xf(13, sh4_fr(13));
    /* fmov fr14,fr15 with SZ=1: xf14 = fr14, xf15 = fr15 */
    sh4_set_xf(14, sh4_fr(14));
    sh4_set_xf(15, sh4_fr(15));
    /* bra 0x8c06145c, delay slot fschg */
    sh4_fschg();
    sh4_set_fr(10, 1.0f);  /* fldi1 fr10 */
    sh4_set_fr(6, 0.0f);   /* fldi0 fr6 */
    sh4_set_fr(2, 0.0f);   /* fldi0 fr2 */
    sh4_set_fr(9, 0.0f);   /* fldi0 fr9 */
    sh4_set_fr(5, 1.0f);   /* fldi1 fr5 */
    sh4_set_fr(1, 0.0f);   /* fldi0 fr1 */
    sh4_set_fr(8, 0.0f);   /* fldi0 fr8 */
    sh4_set_fr(4, 0.0f);   /* fldi0 fr4 */
    sh4_set_fr(0, 1.0f);   /* fldi1 fr0 */
    sh4_set_fr(11, 0.0f);  /* fldi0 fr11 */
    sh4_set_fr(7, 0.0f);   /* fldi0 fr7 */
    sh4_set_fr(3, 0.0f);   /* fldi0 fr3 */
    sh4_set_fr(15, 1.0f);  /* fldi1 fr15 */
    /* rts, delay slot frchg */
    sh4_frchg();
}
