#include "game.h"

/* Starts loading the named file from a memory card into buffer and returns its size in bytes (0 on failure).
 * With no done callback the call waits until the card is free and returns 0 if the load failed. */
s32 Vmu_LoadFile(s32 drive, const char *name, void *buffer, VmuProgressFn progress, VmuDoneFn done)
{
    VmuDrive *vmu;
    s32 bu_drive;
    s32 status;
    s32 bytes;

    bytes = Vmu_GetFileBytes(drive, name);
    if (bytes == 0) {
        return 0;
    }

    vmu = &g_vmuDrives[drive];
    vmu->done_fn = done;
    vmu->progress_fn = progress;
    bu_drive = vmu->drive;

    status = buLoadFile(bu_drive, name, buffer, 0u);
    if (status != 0) {
        return 0;
    }
    if (done != NULL) {
        return bytes;
    }

    do {
        status = Bu_CheckBusy(bu_drive);
    } while (status != 0);

    if (vmu->result != 0) {
        return 0;
    }
    return bytes;
}
