#include "game.h"

/* Queues the settings save: Save_Update runs it on the next frames, starting with the time check. */
void Save_StartSaveSettings(void)
{
    g_saveJob = SAVE_JOB_SETTINGS;
    g_saveStep = SAVE_STEP_CHECK_TIME;
}
