#include "game.h"

/* Records the outcome of a VMU write: result 0 means success. Returns 1 on success, 0 on failure. */
s32 Save_OnWriteDone(s32 drive, s32 result)
{
    (void)drive;
    if (result == 0) {
        g_saveStatus = SAVE_STATUS_DONE;
        return 1;
    }
    g_saveStatus = SAVE_STATUS_FAILED;
    return 0;
}
