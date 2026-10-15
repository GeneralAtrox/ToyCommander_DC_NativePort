#include "game.h"

/* Resets the menu state, the progress and the level records for a new game, then queues the load. */
void Save_NewGame(void)
{
    s32 group;
    s32 number;

    g_mainMenuCursor = 0;
    g_mainMenuAngle = 0;
    g_mainMenuLast = -10;
    g_levelSelectLast = -10;
    g_progressMask = 1;

    Mem_Zero(g_progressFlags, sizeof(g_progressFlags));
    /* Two levels open in group 1 (2 bits per level). */
    g_progressFlags[0] = LEVEL_STATE_OPEN | (LEVEL_STATE_OPEN << LEVEL_STATE_BITS);

    g_bonusWeaponUnlocked = 0;

    for (group = 1; group <= SAVE_LEVEL_GROUPS; group++) {
        for (number = 0; number < SAVE_LEVELS_PER_GROUP; number++) {
            g_levelRecords[group * RECORD_GROUPS_PER_ROW + number].unknown_20 = 0;
        }
    }
    for (number = 0; number < SAVE_BONUS_LEVELS; number++) {
        g_levelRecords[LEVEL_GROUP_COUNT * RECORD_GROUPS_PER_ROW + number].unknown_20 = 0;
    }

    g_saveJob = SAVE_JOB_NEW_GAME;
    g_saveStep = 0;
}
