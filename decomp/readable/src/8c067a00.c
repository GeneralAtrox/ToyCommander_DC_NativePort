#include "game.h"

/* Returns the state record of memory card drive `drive` (no range check). */
VmuDrive *Vmu_GetDrive(s32 drive)
{
    return &g_vmuDrives[drive];
}
