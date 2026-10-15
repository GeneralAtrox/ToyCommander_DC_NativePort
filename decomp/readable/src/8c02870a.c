#include "game.h"

/* Finds the first file on the VMU in the given drive, returning its name in name_out. */
s32 Menu_VmuFindFirst(s32 drive, char *name_out)
{
    return Vmu_FindFirstFile(drive, name_out);
}
