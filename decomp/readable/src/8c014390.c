#include "game.h"

/* Clears the cheat inputs recorded so far. Inputs fill the buffer from the end,
   so the used entries are the last g_cheatInputCount slots. */
void Cheat_ClearInput(void)
{
    s32 count;
    s32 capacity;
    u32 *firstUsed;

    count = g_cheatInputCount;
    if (count <= 0) {
        return;
    }

    capacity = (s32)(sizeof(g_cheatInput) / sizeof(g_cheatInput[0]));
    firstUsed = &g_cheatInput[capacity - count];
    Mem_Zero(firstUsed, (u32)count * sizeof(g_cheatInput[0]));
    g_cheatInputCount = 0;
}
