#include "game.h"

/* Puts the saved tray hook back once no tray hook is set. */
static void Vmu_RestoreTrayHook(void)
{
    if (g_fsTrayHook == NULL && g_fsTrayHookSaved != NULL) {
        g_fsTrayHook = g_fsTrayHookSaved;
        g_fsTrayHookSaved = NULL;
    }
}

/* Called when a VMU operation on a drive finishes: records the result, refreshes the disk info where the
 * operation needs it, and calls the caller's done callback. */
s32 Vmu_OnDone(s32 drive, s32 op, s32 result)
{
    VmuDrive *vmu = &g_vmuDrives[drive];
    s32 status;

    if (op == 1) {
        if (result == 0) {
            status = Bu_GetDiskInfo(drive, &vmu->info);
            if (status == 0) {
                vmu->flags |= 7u;
            } else if (status == BU_DRIVE_BUSY) {
                vmu->flags |= 3u;
            } else if (status != BU_ERR_DISK_NOT_READY) {
                vmu->flags |= 1u;
            }
            vmu->result = status;
        }
    } else if (op == 2) {
        if (vmu->buffer != NULL) {
            Mem_FreeAligned(vmu->buffer);
            vmu->buffer = NULL;
            Vmu_RestoreTrayHook();
        }
        vmu->flags &= ~7u;
        vmu->count = 0;
        vmu->max = 0;
        Mem_Zero(&vmu->info, sizeof(BuDiskInfo));
    } else if (op == 7 || op == 11 || op == 12) {
        if (op == 12 && vmu->buffer != NULL) {
            Mem_FreeAligned(vmu->buffer);
            vmu->buffer = NULL;
        }
        vmu->result = result;
        Bu_GetDiskInfo(drive, &vmu->info);
        if (vmu->done_fn != NULL) {
            vmu->done_fn(drive, result);
            if (op != 11) {
                Vmu_RestoreTrayHook();
            }
        }
    } else {
        vmu->result = result;
        Bu_GetDiskInfo(drive, &vmu->info);
    }

    vmu->op = 0;
    return 0;
}
