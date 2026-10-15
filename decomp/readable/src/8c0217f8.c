#include "game.h"

/* Bonus level (number 7) of a group counts as done once it is DONE or PAR. */
s32 Progress_IsBonusLevelDone(s32 group)
{
    s32 state;

    if (group <= 0 || group >= LEVEL_GROUP_COUNT) {
        return 0;
    }
    state = Progress_GetLevelState(group, LEVEL_BONUS_NUMBER);
    return state > LEVEL_STATE_OPEN;
}
