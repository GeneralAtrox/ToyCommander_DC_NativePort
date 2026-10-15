#include "game.h"

/* Text id of a level's name: 8 levels per group, groups are 1-based. */
s32 Level_GetTextId(s32 group, s32 number)
{
    u32 levelIndex;

    levelIndex = (u32)(group - 1) * 8u + (u32)number;
    return (s32)(levelIndex + LEVEL_TEXT_NAME_BASE);
}
