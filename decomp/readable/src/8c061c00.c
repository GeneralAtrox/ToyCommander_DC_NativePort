#include "game.h"

/* Adds the translation column xf12..xf14 to the accumulator in fr12..fr14.
   xf15 is the w lane and passes through unchanged. */
void Xmtrx_AddTranslationAcc(void)
{
    f32 translation_x = sh4_xf(12);
    f32 translation_y = sh4_xf(13);
    f32 translation_z = sh4_xf(14);
    f32 translation_w = sh4_xf(15);
    f32 sum_x;
    f32 sum_y;
    f32 sum_z;

    /* Stage the translation column in fr0..fr3 (pair moves need SZ=1). */
    sh4_fschg();
    sh4_set_fr(0, translation_x);
    sh4_set_fr(1, translation_y);
    sh4_set_fr(2, translation_z);
    sh4_set_fr(3, translation_w);
    sh4_fschg();

    sum_x = sh4_fr(0) + sh4_fr(12);
    sum_y = sh4_fr(1) + sh4_fr(13);
    sum_z = sh4_fr(2) + sh4_fr(14);
    sh4_set_fr(0, sum_x);
    sh4_set_fr(1, sum_y);
    sh4_set_fr(2, sum_z);

    /* Write the sums back to the xf bank, again as pairs. */
    sh4_fschg();
    sh4_set_xf(12, sh4_fr(0));
    sh4_set_xf(13, sh4_fr(1));
    sh4_set_xf(14, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));
    sh4_fschg();
}
