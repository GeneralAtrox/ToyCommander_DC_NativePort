#include "game.h"

/* Starts the scratch allocator at the given block: the cursor and the base both begin at base. */
void Scratch_Init(u8 *base)
{
    g_scratchCur = base;
    g_scratchBase = base;
}
