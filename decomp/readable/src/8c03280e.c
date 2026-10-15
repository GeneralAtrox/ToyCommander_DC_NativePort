#include "game.h"

/* Stores one level's best times (in SAVE_TIME_UNIT steps) and names into the save slot index. */
static void save_level_record(SettingsSave *settings, u32 index, const LevelRecord *record)
{
    u32 m;

    for (m = 0; m < SAVE_RECORD_TIMES; m++) {
        settings->times[index][m] = (u16)Shc_DivU32(SAVE_TIME_UNIT, (u32)record->times[m]);
        Mem_Copy(settings->names[index][m], record->names[m], 3);
    }
}

/* Fills g_settingsSave from the options, the level records and the screen settings, then marks the save
 * as done when it matches the last saved copy. Returns 0 when the data differs from the copy on the card. */
s32 Save_BuildSettings(void)
{
    SettingsSave *settings = &g_settingsSave;
    LevelRecord *records = g_levelRecords;
    u32 group;
    u32 number;
    u32 i;

    g_saveStatus = SAVE_STATUS_BUSY;
    if (g_vmuSelectedDrive < 0) {
        return 1;
    }

    Mem_Zero(settings, SAVE_SETTINGS_SIZE);

    settings->music_track = (u8)g_optMusicTrack;
    settings->music_volume = (u8)g_optMusicVolume;
    Shc_StrCpyUnaligned(settings->name, g_vmuPlayerName, 0);
    settings->widescreen = (u8)g_optWidescreen;
    settings->split_vertical = (u8)g_optSplitVertical;

    /* Groups 1..7 hold 7 levels each; the record table has 8 entries per group row. */
    for (group = 0; group < SAVE_LEVEL_GROUPS; group++) {
        for (number = 0; number < SAVE_LEVELS_PER_GROUP; number++) {
            save_level_record(settings, group * SAVE_LEVELS_PER_GROUP + number,
                              &records[(group + 1) * RECORD_GROUPS_PER_ROW + number]);
        }
    }

    /* The two bonus levels are records 64 and 65 (group 8). */
    for (i = 0; i < SAVE_BONUS_LEVELS; i++) {
        save_level_record(settings, SAVE_TIMED_LEVELS - SAVE_BONUS_LEVELS + i, &records[64 + i]);
    }

    settings->language = (s8)g_savedLanguage;
    settings->alt_display = (u8)g_optAltDisplay;
    for (i = 0; i < SCREEN_MARGIN_COUNT; i++) {
        settings->margins[i] = g_screenMargins[i];
    }

    if (memcmp(settings, &g_settingsSaved, SAVE_SETTINGS_SIZE) != 0) {
        return 0;
    }
    g_saveStatus = SAVE_STATUS_DONE;
    return 1;
}
