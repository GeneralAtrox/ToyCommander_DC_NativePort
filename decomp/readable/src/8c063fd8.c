#include "game.h"

/* Zeroes the whole sprite system state block. */
void SpriteSys_ClearState(void)
{
    Mem_Zero(g_spriteSysState, sizeof(g_spriteSysState));
}
