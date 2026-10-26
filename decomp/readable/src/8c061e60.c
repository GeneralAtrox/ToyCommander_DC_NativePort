#include "game.h"

/* One pass of the FPU register shuffle: moves the row vectors into place,
 * clears the w lanes and transforms fv0, fv4 and fv8 by the matrix. */
static void shuffle_and_transform(void)
{
    sh4_set_fr(11, sh4_fr(6));
    sh4_set_fr(7, sh4_fr(2));
    sh4_set_fr(3, sh4_fr(1));
    sh4_set_fr(6, sh4_fr(9));
    sh4_set_fr(2, sh4_fr(8));
    sh4_set_fr(1, sh4_fr(4));
    sh4_set_fr(9, sh4_fr(11));
    sh4_set_fr(8, sh4_fr(7));
    sh4_set_fr(4, sh4_fr(3));
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
}

/* Shared tail: transforms the 3x3 rows twice in the other FP bank, restores
 * fr12..fr15 from the caller's saved values and jumps to the return address. */
void Xmtrx_RotateMat3Tail(XmtrxReturnFn ret, f32 saved_fr15, f32 saved_fr14, f32 saved_fr13, f32 saved_fr12)
{
    sh4_frchg();
    shuffle_and_transform();
    shuffle_and_transform();
    sh4_frchg();

    sh4_set_fr(15, saved_fr15);
    sh4_set_fr(14, saved_fr14);
    sh4_set_fr(13, saved_fr13);
    sh4_set_fr(12, saved_fr12);

    ret();
}
