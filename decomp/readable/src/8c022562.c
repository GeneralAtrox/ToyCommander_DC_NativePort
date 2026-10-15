#include "game.h"

/* Deletes a file on the VMU in the given drive; the work is done by Vmu_DeleteFile. */
s32 Menu_DeleteVmuFile(s32 drive, const char *name, VmuProgressFn progress, VmuDoneFn done)
{
    return Vmu_DeleteFile(drive, name, progress, done);
}
