#include "game.h"

/* Clears name_out, then asks the SDK for the next file on the drive's card. The card's own drive number
 * (the first field of its VmuDrive) is what buFindNextFile takes. */
s32 Vmu_FindNextFile(s32 drive, char *name_out)
{
    VmuDrive *vmu = &g_vmuDrives[drive];

    name_out[0] = '\0';
    return buFindNextFile(vmu->drive, name_out);
}
