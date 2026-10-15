#include "game.h"

/* The settings file on the selected VMU still has the time stamp read at the last check. */
static s32 Save_SettingsTimeMatches(void)
{
    BuFileInfo info;

    if (Bu_GetFileInfo(g_vmuSelectedDrive, g_strSettingsFileName, &info) != 0) {
        return 0;
    }
    return memcmp(g_settingsFileTime, &info.time, (u32)sizeof(BUS_TIME)) == 0;
}

/* The settings file exists on the selected VMU. */
static s32 Save_SettingsExists(void)
{
    return Vmu_FileExists(g_vmuSelectedDrive, g_strSettingsFileName);
}

/* A job's last step: the next job starts with the time check. */
static void Save_EndJob(void)
{
    g_saveStep = SAVE_STEP_CHECK_TIME;
    g_saveStatus = SAVE_STATUS_BUSY;
}

static void Save_CopySettings(void)
{
    Mem_Copy(&g_settingsSaved, &g_settingsSave, SAVE_SETTINGS_SIZE);
}

static void Save_CopyProgress(void)
{
    Mem_Copy(&g_progressSaved, &g_progressSave, SAVE_PROGRESS_SIZE);
}

/* Start of a load: the settings file is read if it exists, else the settings are written. */
static void Save_BeginLoad(void)
{
    g_saveStep = 1;
    if (Save_SettingsExists() == 0) {
        Save_WriteSettings();
        return;
    }
    if (Save_LoadSettings() != 0) {
        g_saveStatus = SAVE_STATUS_DONE;
        return;
    }
    g_saveStatus = SAVE_STATUS_FAILED;
}

/* Step 0 of a job: its first VMU operation. */
static s32 Save_StartJob(s32 job)
{
    switch (job) {
    case SAVE_JOB_LOAD:
    case SAVE_JOB_NEW_GAME:
        Save_BeginLoad();
        return 0;
    case SAVE_JOB_SETTINGS:
    case SAVE_JOB_ALL:
        g_saveStep = 1;
        Save_WriteSettings();
        return 0;
    case SAVE_JOB_PROGRESS:
        g_saveStep = 1;
        Save_WriteProgress(0);
        return 0;
    default:
        return 0;
    }
}

/* Last step of a load or of a save-all: the settings and progress copies are made. */
static s32 Save_EndAll(void)
{
    Save_EndJob();
    Save_CopySettings();
    Save_CopyProgress();
    Save_ReadFileTime();
    return 1;
}

/* Steps 1 and up of a job, once the previous VMU operation is done. */
static s32 Save_ContinueJob(s32 job, s32 step)
{
    if (job == SAVE_JOB_SETTINGS) {
        Save_EndJob();
        Save_CopySettings();
        Save_ReadFileTime();
        return 1;
    }
    if (job == SAVE_JOB_PROGRESS) {
        Save_EndJob();
        Save_CopyProgress();
        return 1;
    }
    if (job != SAVE_JOB_LOAD && job != SAVE_JOB_NEW_GAME && job != SAVE_JOB_ALL) {
        return 0;
    }
    if (step >= 2) {
        return Save_EndAll();
    }
    g_saveStep = step + 1;
    g_saveStatus = SAVE_STATUS_BUSY;
    if (job == SAVE_JOB_LOAD) {
        if (Save_LoadProgress() != 0) {
            g_saveStatus = SAVE_STATUS_DONE;
        } else {
            g_saveStatus = SAVE_STATUS_FAILED;
        }
        return 0;
    }
    if (job == SAVE_JOB_NEW_GAME) {
        Save_WriteProgress(1);
        return 0;
    }
    Save_WriteProgress(0);
    return 0;
}

/* A failed save waits for the player's menu choice: cancel ends the save, entry 0 checks the time again. */
static s32 Save_UpdateFailed(void)
{
    s32 choice;

    g_menuFlags |= MENU_FLAG_ACTOR_INFO_TEXT;
    choice = g_menuChoice;
    if (choice == MENU_CHOICE_CANCEL) {
        g_vmuPlayerDrive = -1;
        g_vmuSelectedDrive = -1;
        g_menuFlags &= ~MENU_FLAG_ACTOR_INFO_TEXT;
        g_saveStatus = SAVE_STATUS_BUSY;
        return -1;
    }
    if (choice == 0) {
        g_saveStep = SAVE_STEP_CHECK_TIME;
        g_saveStatus = SAVE_STATUS_BUSY;
        g_menuFlags &= ~MENU_FLAG_ACTOR_INFO_TEXT;
    }
    return 0;
}

/* Runs one step of the save job in g_saveJob, once per frame. Returns 1 when a job's data has been copied
 * to the saved copies, -1 when a failed save is cancelled, else 0. */
s32 Save_Update(void)
{
    s32 status = g_saveStatus;
    s32 step;
    s32 job;

    if (status == SAVE_STATUS_FAILED) {
        return Save_UpdateFailed();
    }
    step = g_saveStep;
    if (step < 0) {
        /* SAVE_STEP_CHECK_TIME: the settings file must still have the time read before. */
        if (Save_SettingsTimeMatches() != 0) {
            g_saveStep = 0;
        } else {
            g_saveStatus = SAVE_STATUS_FAILED;
        }
        return 0;
    }
    job = g_saveJob;
    if (step == 0) {
        return Save_StartJob(job);
    }
    if (status != SAVE_STATUS_DONE) {
        return 0;
    }
    return Save_ContinueJob(job, step);
}
