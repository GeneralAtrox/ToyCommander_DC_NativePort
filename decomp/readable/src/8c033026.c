#include "game.h"

/* Reads the progress file of the selected VMU ("TOY_COMM." + player name) and applies it to the game.
 * Returns 0 when the file did not load. */
s32 Save_LoadProgress(void)
{
    ProgressSave *save = &g_progressSave;
    char file_name[VMU_FILE_NAME_LEN] = { 'T', 'O', 'Y', '_', 'C', 'O', 'M', 'M', '.', '\0' };
    VmsHeader *file;
    void *data;
    LevelRecord *record;
    s32 result;
    s32 preset;
    s32 group;
    s32 number;
    s32 n;

    g_saveStatus = SAVE_STATUS_BUSY;
    strcat(file_name, g_vmuPlayerName);

    /* The file is read into the free end of the resource buffer, rounded up to 4 bytes. */
    file = (VmsHeader *)(((uintptr_t)g_resBufCur + 3) & ~(uintptr_t)3);
    result = Vmu_LoadFile(g_vmuSelectedDrive, file_name, file, (VmuProgressFn)NULL, (VmuDoneFn)NULL);
    if (result != 1024) {
        return 0;
    }

    data = Vms_GetData(file);
    Mem_Copy(save, data, SAVE_PROGRESS_SIZE);

    g_progressMask = save->progress_mask;
    Mem_Copy(g_progressFlags, save->progress, sizeof(g_progressFlags));

    preset = save->control_preset;
    g_controlPreset = preset;
    g_helpPage = preset;
    g_bonusWeaponUnlocked = save->bonus_weapon;
    g_optInvertYA = save->invert_a;
    g_optInvertYB = save->invert_b;
    g_optReverseSteer = save->reverse_steer;

    Input_ApplyPresetAll(g_controlPreset);

    /* Best times of groups 1..7; group 8 holds the two bonus levels. */
    for (group = 0; group < SAVE_LEVEL_GROUPS; group++) {
        for (number = 0; number < SAVE_LEVELS_PER_GROUP; number++) {
            record = &g_levelRecords[RECORD_GROUPS_PER_ROW * (group + 1) + number];
            record->unknown_20 = save->best_times[group][number];
        }
    }
    for (n = 0; n < SAVE_BONUS_LEVELS; n++) {
        record = &g_levelRecords[RECORD_GROUPS_PER_ROW * (SAVE_LEVEL_GROUPS + 1) + n];
        record->unknown_20 = save->bonus_times[n];
    }

    if (save->version >= SAVE_PROGRESS_VERSION) {
        g_mainMenuCursor = save->main_menu_cursor;
        g_mainMenuAngle = save->main_menu_angle;
    } else {
        g_mainMenuCursor = 0;
        g_mainMenuAngle = 0;
    }
    g_mainMenuLast = -10;
    g_levelSelectLast = -10;
    return 1;
}
