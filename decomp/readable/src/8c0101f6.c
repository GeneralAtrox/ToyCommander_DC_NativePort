#include "game.h"

/* Brings up the shared world data, then the level data. Returns the sum of both
   results, or 0 as soon as either step returns 0. */
s32 World_InitAll(void)
{
    u32 shared;
    u32 level;

    shared = (u32)World_InitShared();
    if (shared == 0) {
        return 0;
    }

    level = (u32)World_InitLevel();
    if (level == 0) {
        return 0;
    }

    return (s32)(shared + level);
}
