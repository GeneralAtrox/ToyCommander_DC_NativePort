#include "game.h"

/* Queues the load job: Save_Update loads the settings file, then the progress file. */
void Save_StartLoad(void)
{
    g_saveJob = SAVE_JOB_LOAD;
    g_saveStep = 0;
}
