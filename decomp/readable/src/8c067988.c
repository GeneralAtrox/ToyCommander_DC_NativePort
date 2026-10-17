#include "game.h"

/* Returns 1 if the memory card's file name exists on the drive, else 0. */
s32 Vmu_FileExists(s32 drive, const char *name)
{
    s32 found = buIsExistFile(g_vmuDrives[drive].drive, name);

    return found == 0;
}
