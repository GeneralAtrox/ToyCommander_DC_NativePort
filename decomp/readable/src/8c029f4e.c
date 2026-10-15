#include "game.h"

/* Extracts the 2-bit state at bit position shift of a flag word. The shift is computed in u32, so a bad
 * level number can give a shift of 0, above 2^31 (left shift on SH-4) or a multiple of 32 (gives 0). */
static u32 level_field(u32 word, u32 shift)
{
    u32 leftCount;

    if (shift == 0 || shift > 0x80000000u) {
        leftCount = (0u - shift) & 31u;
        return (word << leftCount) & LEVEL_STATE_MASK;
    }
    if ((shift & 31u) == 0) {
        return 0;
    }
    return (word >> (shift & 31u)) & LEVEL_STATE_MASK;
}

/* Returns the level state (LEVEL_STATE_*) of a level in a group. Groups 1..7 each have a word of 8 levels;
 * group 8 and above share the word of group 8 and only levels 1 and 2 are valid there. */
s32 Progress_GetLevelState(s32 group, s32 number)
{
    u32 flags;

    if (group < LEVEL_GROUP_COUNT) {
        flags = g_progressFlags[group - 1];
        return (s32)level_field(flags, (u32)LEVEL_STATE_BITS * ((u32)number - 1u));
    }
    if (number > 2) {
        return LEVEL_STATE_LOCKED;
    }
    flags = g_progressFlags[LEVEL_GROUP_COUNT - 1];
    if (group == LEVEL_GROUP_COUNT && number == 1) {
        return (s32)(flags & LEVEL_STATE_MASK);
    }
    return (s32)((flags >> LEVEL_STATE_BITS) & LEVEL_STATE_MASK);
}
