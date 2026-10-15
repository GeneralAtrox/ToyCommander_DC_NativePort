#include "game.h"

/* Queues a progress save: Save_Update runs the job on the next frame, starting at the check-time step. */
void Save_StartSaveProgress(void)
{
    g_saveJob = SAVE_JOB_PROGRESS;
    g_saveStep = SAVE_STEP_CHECK_TIME;
}
