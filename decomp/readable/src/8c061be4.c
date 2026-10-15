#include "game.h"

/* Builds a translation vector (x, y, z, 1) in the front bank, transforms it
   with the matrix at fv0, and copies the result into the back bank xf12..xf15. */
void Xmtrx_TranslateXyz(f32 x, f32 y, f32 z)
{
    sh4_set_fr(2, x);
    sh4_set_fr(1, y);
    sh4_set_fr(0, z);
    sh4_set_fr(3, 1.0f);
    sh4_ftrv_fv(0);
    sh4_fschg();
    sh4_set_xf(12, sh4_fr(0));
    sh4_set_xf(13, sh4_fr(1));
    sh4_set_xf(14, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));
    sh4_fschg();
}
