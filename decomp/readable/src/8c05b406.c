#include "game.h"

/* Rewinds the scratch allocator to the start of its buffer. */
void Scratch_Reset(void)
{
    g_scratchCur = g_scratchBase;
}
