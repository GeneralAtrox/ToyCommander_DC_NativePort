#include "game.h"

/* Clears the working FP registers, sets fr15 to 1.0 and swaps register banks. */
void Xmtrx_FinishLoad(void)
{
    sh4_set_fr(14, 0.0f);
    sh4_set_fr(13, 0.0f);
    sh4_set_fr(12, 0.0f);
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(15, 1.0f);
    sh4_frchg();
}
