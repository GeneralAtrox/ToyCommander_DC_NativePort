#include "game.h"

/* Text id of a level's description: 8 levels per group, offset by LEVEL_TEXT_DESC_BASE. */
s32 Level_GetDescTextId(s32 group, s32 number)
{
    u32 index;

    index = (u32)(group - 1) * LEVEL_GROUP_COUNT + (u32)number;
    return (s32)(index + LEVEL_TEXT_DESC_BASE);
}
