#include "game.h"

/* The progress callback as the original calls it: drive, count and max in r4..r6, and max again in r7. */
typedef void (*VmuProgressCall)(s32 drive, s32 count, s32 max, s32 extra);

/* Stores the progress of a memory card operation in its drive and reports it to the drive's progress callback,
 * for the operations that report progress (VMU_OP_PROGRESS_*). */
s32 Vmu_OnProgress(s32 drive, s32 op, u32 count, u32 max)
{
    VmuDrive *vmu = &g_vmuDrives[drive];
    VmuProgressCall progress;

    vmu->count = count;
    vmu->max = max;
    vmu->op = op;

    if (op != VMU_OP_PROGRESS_A && op != VMU_OP_PROGRESS_B && op != VMU_OP_PROGRESS_C) {
        return 0;
    }

    progress = (VmuProgressCall)vmu->progress_fn;
    if (progress != NULL) {
        progress(drive, (s32)count, (s32)max, (s32)max);
    }
    return 0;
}
