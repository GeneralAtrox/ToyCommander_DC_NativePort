#include "game.h"

/* Queues a full save (settings, then progress): Save_Update picks up the job on its next frame. */
void Save_StartSaveAll(void)
{
    g_saveJob = SAVE_JOB_ALL;
    g_saveStep = SAVE_STEP_CHECK_TIME;
}
