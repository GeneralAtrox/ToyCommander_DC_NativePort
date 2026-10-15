#include "game.h"

/* Starts a file operation on a memory card drive. With no done callback it waits until the card is no longer
 * busy and returns 1 when the operation succeeded. With a done callback it returns 1 once the operation has
 * started. The fs tray hook is suspended while the operation runs. */
s32 Vmu_RunFileOp10(s32 drive, const char *name, s32 value8, VmuProgressFn progress, VmuDoneFn done)
{
    VmuDrive *vmu = &g_vmuDrives[drive];
    FsTrayHookFn hook;
    s32 drive_num;
    s32 start_result;
    s32 busy;
    s32 ok = 0;

    vmu->done_fn = done;
    vmu->progress_fn = progress;

    hook = g_fsTrayHook;
    drive_num = vmu->drive;
    if (hook != NULL) {
        g_fsTrayHookSaved = hook;
        g_fsTrayHook = NULL;
    }

    start_result = Bu_FileOp10(drive_num, name, 0, (s32)(s8)(u8)value8);
    if (start_result == 0) {
        if (done == NULL) {
            do {
                busy = Bu_CheckBusy(drive_num);
            } while (busy != 0);
            if (vmu->result == 0) {
                ok = 1;
            }
        } else {
            ok = 1;
        }
    }

    if (g_fsTrayHook == NULL && g_fsTrayHookSaved != NULL) {
        g_fsTrayHook = g_fsTrayHookSaved;
        g_fsTrayHookSaved = NULL;
    }
    return ok;
}
