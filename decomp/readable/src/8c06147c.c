#include "game.h"

/* Copies the translation column of the matrix from the back bank (xf12..xf15)
   into fr12..fr15, then swaps the register banks back. */
void Xmtrx_TranslationToAcc(void)
{
    sh4_fschg();
    sh4_set_fr(14, sh4_xf(14));
    sh4_set_fr(15, sh4_xf(15));
    sh4_set_fr(12, sh4_xf(12));
    sh4_set_fr(13, sh4_xf(13));
    sh4_frchg();
}
