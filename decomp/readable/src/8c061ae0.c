#include "game.h"

/* Puts a uniform scale on the diagonal of the matrix in the back bank (xf registers) and finishes the load.
 * The scale is taken from fr4 after the bank switch, so the parameter itself is not read. */
void Xmtrx_LoadScale(f32 scale)
{
    (void)scale;

    sh4_frchg();
    sh4_set_fr(10, sh4_fr(4));
    sh4_set_fr(5, sh4_fr(4));
    sh4_set_fr(0, sh4_fr(4));
    sh4_set_fr(6, 0.0f);
    sh4_set_fr(2, 0.0f);
    sh4_set_fr(9, 0.0f);
    sh4_set_fr(1, 0.0f);
    sh4_set_fr(8, 0.0f);
    sh4_set_fr(4, 0.0f);

    Xmtrx_FinishLoad();
}
