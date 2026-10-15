#include "game.h"

/* Looks at each progress group that is open and unlocks the levels that
   follow from how well its first six levels were done. A group whose six
   levels are all good counts toward the bonus level 9. */
void Progress_UnlockLevels(void)
{
    s32 group;
    s32 number;
    s32 result;
    s32 startedCount;
    s32 goodCount;
    s32 excellentCount;
    s32 fullGroupCount;
    u16 maskBefore;

    fullGroupCount = 0;
    maskBefore = g_progressMask;

    for (group = 1; group < 8; group++) {
        if ((((u32)1 << (group - 1)) & g_progressMask) == 0) {
            continue;
        }

        startedCount = 0;
        goodCount = 0;
        excellentCount = 0;
        for (number = 1; number <= 6; number++) {
            result = Progress_GetLevelState(group, number);
            if (result != 0) {
                startedCount++;
            }
            if (result > 1) {
                goodCount++;
            }
            if (result > 2) {
                excellentCount++;
            }
        }

        if (goodCount >= 6) {
            fullGroupCount++;
        }

        if (startedCount == 2) {
            if (goodCount > 0) {
                Progress_RaiseLevelState(group, 3, 1);
                Progress_RaiseLevelState(group, 4, 1);
            }
        } else if (startedCount == 4) {
            if (goodCount > 1) {
                Progress_RaiseLevelState(group, 5, 1);
                Progress_RaiseLevelState(group, 6, 1);
            }
        } else if (startedCount == 6) {
            if (goodCount > 2) {
                Progress_RaiseLevelState(group + 1, 1, 1);
                if (group < 7) {
                    Progress_RaiseLevelState(group + 1, 2, 1);
                }
            }
            if (excellentCount > 3) {
                Progress_RaiseLevelState(group, 7, 1);
            }
        }
    }

    if (fullGroupCount >= 7) {
        Progress_RaiseLevelState(9, 1, 1);
    }

    if (maskBefore != g_progressMask) {
        g_levelSelectHint = 1;
    }
}
