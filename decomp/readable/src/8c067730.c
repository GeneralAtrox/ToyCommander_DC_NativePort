#include "game.h"

/* Deletes a file on a memory card. Without a done callback it waits until the card is free and reports the
 * result; the tray hook is parked during the call (restored here only in that case). Returns 1 on success. */
s32 Vmu_DeleteFile(s32 drive, const char *name, VmuProgressFn progress, VmuDoneFn done)
{
    VmuDrive *vmu = &g_vmuDrives[drive];
    s32 drive_no;
    s32 status;
    s32 ok = 0;

    vmu->done_fn = done;
    vmu->progress_fn = progress;
    drive_no = vmu->drive;

    if (g_fsTrayHook != NULL) {
        g_fsTrayHookSaved = g_fsTrayHook;
        g_fsTrayHook = NULL;
    }

    status = Bu_DeleteFile(drive_no, name);
    if (status == 0) {
        if (done == NULL) {
            do {
                status = Bu_CheckBusy(drive_no);
            } while (status != 0);
            if (vmu->result == 0) {
                ok = 1;
            }
        } else {
            ok = 1;
        }
    }

    if (done == NULL) {
        if (g_fsTrayHook == NULL && g_fsTrayHookSaved != NULL) {
            g_fsTrayHook = g_fsTrayHookSaved;
            g_fsTrayHookSaved = NULL;
        }
    }

    return ok;
}
