#include "game.h"

/* Clears name_out and asks the SDK for the first file on the drive's memory card. */
s32 Vmu_FindFirstFile(s32 drive, char *name_out)
{
    name_out[0] = '\0';
    buFindFirstFile(g_vmuDrives[drive].drive, name_out);
    return 0;
}
