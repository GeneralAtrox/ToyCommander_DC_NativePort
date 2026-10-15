#include "game.h"

/* Advances the VMU file search on the given drive and returns the result of Vmu_FindNextFile. */
s32 Menu_VmuFindNext(s32 drive, char *name_out)
{
    return Vmu_FindNextFile(drive, name_out);
}
