#include "game.h"

// Saves the current scratch allocation position so it can be rewound to later.
void Scratch_Mark(void)
{
    g_scratchMark = g_scratchCur;
}
