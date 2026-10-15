#include "game.h"

/* SH-4 shad: shifts left for a non-negative amount, arithmetic right for a negative one.
 * Only bits 4..0 of the amount are used, so an amount of -32 fills with the sign bit. */
static u32 ShiftByAmount(u32 value, s32 amount)
{
    if (amount >= 0) {
        return value << (amount & 0x1f);
    }
    if ((amount & 0x1f) == 0) {
        return ((s32)value < 0) ? 0xffffffffu : 0u;
    }
    return (u32)((s32)value >> ((~amount & 0x1f) + 1));
}

/* Raises the state of one level, if the new state is higher than the current one.
 * Groups 1..7 keep 2 bits per level number in their own word; group 8 and above
 * share the word of group 7. Bit (group - 1) of g_progressMask marks a group with progress. */
void Progress_RaiseLevelState(s32 group, s32 number, s32 state)
{
    s32 slot;
    s32 shift;
    u32 bits;

    if (Progress_GetLevelState(group, number) >= state) {
        return;
    }

    if (state != 0) {
        g_progressMask = (u16)(g_progressMask | ShiftByAmount(1u, group - 1));
    }

    if (group >= LEVEL_GROUP_COUNT) {
        if (number > 2) {
            return;
        }
        if (group == LEVEL_GROUP_COUNT && number == 1) {
            shift = 0;
        } else {
            shift = 2;
        }
        slot = LEVEL_GROUP_COUNT - 1;
    } else {
        shift = (s32)(((u32)number - 1u) << 1);
        slot = group - 1;
    }

    bits = (u32)state & LEVEL_STATE_MASK;
    g_progressFlags[slot] = (u16)((g_progressFlags[slot] & ~ShiftByAmount(LEVEL_STATE_MASK, shift))
                                  | ShiftByAmount(bits, shift));
}
