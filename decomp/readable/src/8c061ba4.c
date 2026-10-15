#include "game.h"

/* Squared length of the first four xf values, with the fourth term zeroed.
 * The FPU is switched to the front bank (SZ=1) to load the xf pairs, then back to SZ=0 for fipr. */
f32 Xmtrx_AxisZLengthSq(void)
{
    f32 length_sq;

    sh4_fschg();
    sh4_set_fr(0, sh4_xf(0));
    sh4_set_fr(1, sh4_xf(1));
    sh4_set_fr(2, sh4_xf(2));
    sh4_set_fr(3, sh4_xf(3));
    sh4_fschg();

    /* fr3 is zeroed before fipr: it is the fourth term of the dot product */
    sh4_set_fr(3, 0.0f);
    sh4_fipr_fv(0, 0);

    length_sq = sh4_fr(3);
    sh4_set_fr(0, length_sq);
    return length_sq;
}
