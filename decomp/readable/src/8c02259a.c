#include "game.h"

/* Marks every progress group/number pair from 7 down to 1 as state 1, then
   marks group 8 / number 1 as well. */
void Progress_UnlockAll(void)
{
    s32 group;
    s32 number;

    for (group = 7; group >= 1; group--) {
        for (number = 7; number >= 1; number--) {
            Progress_RaiseLevelState(group, number, 1);
        }
    }

    Progress_RaiseLevelState(8, 1, 1);
}
