#include "game.h"

/* Builds the progress save in g_progressSave from the live progress, options and menu state, then compares it
 * with g_progressSaved. Returns 1 when no drive is selected or the build matches the saved copy, else 0. */
s32 Save_BuildProgress(void)
{
    ProgressSave *save = &g_progressSave;
    const LevelRecord *record;
    s32 group;
    s32 level;
    s32 i;

    g_saveStatus = SAVE_STATUS_BUSY;
    if (g_vmuSelectedDrive < 0) {
        return 1;
    }

    Mem_Zero(save, SAVE_PROGRESS_SIZE);

    save->progress_mask = g_progressMask;
    Mem_Copy(save->progress, g_progressFlags, (u32)sizeof(g_progressFlags));
    save->control_preset = (u8)g_controlPreset;
    save->bonus_weapon = (u8)g_bonusWeaponUnlocked;
    save->invert_a = (u8)g_optInvertYA;
    save->invert_b = (u8)g_optInvertYB;
    save->reverse_steer = (u8)g_optReverseSteer;
    save->version = SAVE_PROGRESS_VERSION;
    save->main_menu_angle = g_mainMenuAngle;
    save->main_menu_last = g_mainMenuLast;
    save->record_index = g_menuRecordIndex;
    save->main_menu_cursor = g_mainMenuCursor;

    /* Best times of the levels in groups 1..7 (group 0 of the record table is not saved). */
    for (group = 0; group < SAVE_LEVEL_GROUPS; group++) {
        for (level = 0; level < SAVE_LEVELS_PER_GROUP; level++) {
            record = &g_levelRecords[(group + 1) * RECORD_GROUPS_PER_ROW + level];
            save->best_times[group][level] = record->unknown_20;
        }
    }

    /* The two bonus levels are the first two records of group 8. */
    for (i = 0; i < SAVE_BONUS_LEVELS; i++) {
        record = &g_levelRecords[(SAVE_LEVEL_GROUPS + 1) * RECORD_GROUPS_PER_ROW + i];
        save->bonus_times[i] = record->unknown_20;
    }

    if (memcmp(save, &g_progressSaved, SAVE_PROGRESS_SIZE) != 0) {
        return 0;
    }
    g_saveStatus = SAVE_STATUS_DONE;
    return 1;
}
