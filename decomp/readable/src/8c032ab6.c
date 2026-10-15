#include "game.h"

/* Copies the saved times and names of one timed level into its LevelRecord. Timed level n is group 1 + n / 7,
 * slot n % 7; the two bonus levels (49, 50) are group 8. */
static void Save_CopyLevelRecord(s32 timed)
{
    LevelRecord *record;
    s32 k;

    record = &g_levelRecords[(timed / SAVE_LEVELS_PER_GROUP + 1) * RECORD_GROUPS_PER_ROW
                             + timed % SAVE_LEVELS_PER_GROUP];
    for (k = 0; k < SAVE_RECORD_TIMES; k++) {
        record->times[k] = SAVE_TIME_UNIT * g_settingsSave.times[timed][k];
        Mem_Copy(record->names[k], g_settingsSave.names[timed][k], 3);
        record->names[k][RECORD_NAME_LEN - 1] = 0;
    }
}

/* Reads the settings file from the VMU into g_settingsSave and applies it to the options, the level records,
 * the language and the screen margins. Returns 1 when the file was read, 0 when the VMU load failed. */
s32 Save_LoadSettings(void)
{
    u8 *buffer;
    void *settings;
    s32 volume;
    s32 language;
    s32 i;
    s32 timed;

    g_saveStatus = SAVE_STATUS_BUSY;
    /* the file is read into the free part of the resource buffer, 4-byte aligned */
    buffer = (u8 *)(uintptr_t)(((u32)(uintptr_t)g_resBufCur + 3) & 0xfffffffcu);
    if (Vmu_LoadFile(g_vmuSelectedDrive, g_strSettingsFileName, buffer, NULL, NULL) != 0x1000) {
        return 0;
    }

    settings = Vms_GetData((const VmsHeader *)buffer);
    Mem_Copy(&g_settingsSave, settings, SAVE_SETTINGS_SIZE);

    g_optMusicTrack = g_settingsSave.music_track;
    g_optMusicTrackEdit = g_settingsSave.music_track;
    g_optMusicVolume = g_settingsSave.music_volume;
    g_optMusicVolumeEdit = g_settingsSave.music_volume;
    volume = g_optMusicVolume;
    if (g_optStereo == 0) {
        volume = sh4_ftrc((f32)volume * 1.0f);
    }
    Cdda_SetVolume(volume);

    g_optWidescreen = g_settingsSave.widescreen;
    g_optWidescreenEdit = g_settingsSave.widescreen;
    g_optSplitVertical = g_settingsSave.split_vertical;
    g_optSplitVerticalEdit = g_settingsSave.split_vertical;
    Viewports_Layout();
    Display_ApplyWidescreen();

    for (timed = 0; timed < SAVE_TIMED_LEVELS; timed++) {
        Save_CopyLevelRecord(timed);
    }

    language = g_settingsSave.language;
    g_savedLanguage = language;
    if (language >= 0 && g_language != g_savedLanguage) {
        g_languageCursor = language;
        g_language = language;
        Text_LoadLanguage(language);
    }

    for (i = 0; i < SCREEN_MARGIN_COUNT; i++) {
        g_screenMargins[i] = g_settingsSave.margins[i];
    }
    ScreenMargins_BeginEdit();
    Save_ReadFileTime();
    return 1;
}
