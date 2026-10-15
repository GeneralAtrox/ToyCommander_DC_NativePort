#include "game.h"

/* Calls Xmtrx_MulLoaded with no arguments (see raw.c). */
void Xmtrx_MulPop(void)
{
    Xmtrx_MulLoaded(NULL, NULL);
}
