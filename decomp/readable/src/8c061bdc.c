#include "game.h"

/* Transforms the point (fr12, fr13, fr14, 1.0) by XMTRX and stores the result in xf12..xf15. */
void Xmtrx_TranslateAcc(void)
{
    sh4_set_fr(2, sh4_fr(14));
    sh4_set_fr(1, sh4_fr(13));
    sh4_set_fr(0, sh4_fr(12));
    sh4_set_fr(3, 1.0f);
    sh4_ftrv_fv(0);
    sh4_fschg();
    sh4_set_xf(12, sh4_fr(0));
    sh4_set_xf(13, sh4_fr(1));
    sh4_set_xf(14, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));
    sh4_fschg();
}
