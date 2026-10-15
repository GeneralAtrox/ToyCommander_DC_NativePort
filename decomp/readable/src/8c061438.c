#include "game.h"

/* Loads the identity matrix into the translation accumulator (XMTRX). The current
 * fr12..fr15 (the translation column) are first kept in the back bank xf12..xf15,
 * then fr0..fr15 are set to the identity and frchg swaps the banks, so XMTRX gets the identity. */
void Xmtrx_LoadTranslationAcc(void)
{
    int index;

    sh4_fschg();
    for (index = 12; index < 16; index++) {
        sh4_set_xf(index, sh4_fr(index));
    }
    sh4_fschg();

    sh4_set_fr(10, 1.0f);
    sh4_set_fr(6, 0.0f);
    sh4_set_fr(2, 0.0f);
    sh4_set_fr(9, 0.0f);
    sh4_set_fr(5, 1.0f);
    sh4_set_fr(1, 0.0f);
    sh4_set_fr(8, 0.0f);
    sh4_set_fr(4, 0.0f);
    sh4_set_fr(0, 1.0f);
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(15, 1.0f);

    sh4_frchg();
}
