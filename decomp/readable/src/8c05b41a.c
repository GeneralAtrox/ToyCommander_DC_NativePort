#include "game.h"

/* Frees everything allocated from the scratch heap since Scratch_Mark: the cursor goes back to the mark. */
void Scratch_Release(void)
{
    g_scratchCur = g_scratchMark;
}
