#include "game.h"

/* Runs the shared multiply loader with no loader and a zero argument, passing the vector accumulator's fr12 through. */
void Xmtrx_MulPop(void)
{
    Xmtrx_MulLoaded(0, 0, sh4_fr(12));
}
