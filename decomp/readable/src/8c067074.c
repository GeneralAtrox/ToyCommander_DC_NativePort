#include "game.h"

/* Stores the progress of a memory card operation in its drive and reports it to the drive's progress callback,
 * for the operations that report progress (VMU_OP_PROGRESS_*). */
s32 Vmu_OnProgress(s32 drive, s32 op, u32 count, u32 max)
{
    VmuDrive *vmu = &g_vmuDrives[drive];
    VmuProgressFn progress;

    vmu->count = count;
    vmu->max = max;
    vmu->op = op;

    if (op != VMU_OP_PROGRESS_A && op != VMU_OP_PROGRESS_B && op != VMU_OP_PROGRESS_C) {
        return 0;
    }

    progress = vmu->progress_fn;
    if (progress != NULL) {
        progress(drive, (s32)count, (s32)max);
    }
    return 0;
}
