#include "game.h"

/* Loads v as a point (w = 1), transforms it by the xf-bank matrix and copies the result into xf12..xf15. */
void Xmtrx_Translate(const Vec3 *v)
{
    sh4_set_fr(2, v->x);
    sh4_set_fr(1, v->y);
    sh4_set_fr(0, v->z);
    sh4_set_fr(3, 1.0f);
    sh4_ftrv_fv(0);
    sh4_fschg();
    sh4_set_xf(12, sh4_fr(0));
    sh4_set_xf(13, sh4_fr(1));
    sh4_set_xf(14, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));
    sh4_fschg();
}
