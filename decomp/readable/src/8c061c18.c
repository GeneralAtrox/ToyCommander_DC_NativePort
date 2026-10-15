#include "game.h"

/* Adds the translation v into the translation column of the matrix accumulator (xf12..xf14).
 * The sums are formed in fr0..fr2 and the register side effects of the original are kept. */
void Xmtrx_AddTranslation(const Vec3 *v)
{
    sh4_set_fr(4, v->x);
    sh4_set_fr(5, v->y);
    sh4_set_fr(6, v->z);

    sh4_set_fr(0, sh4_xf(VACC_Z));
    sh4_set_fr(1, sh4_xf(VACC_Y));
    sh4_set_fr(2, sh4_xf(VACC_X));
    sh4_set_fr(3, sh4_xf(15));

    sh4_set_fr(0, sh4_fr(0) + sh4_fr(6));
    sh4_set_fr(1, sh4_fr(1) + sh4_fr(5));
    sh4_set_fr(2, sh4_fr(2) + sh4_fr(4));

    sh4_set_xf(VACC_Z, sh4_fr(0));
    sh4_set_xf(VACC_Y, sh4_fr(1));
    sh4_set_xf(VACC_X, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));
}
