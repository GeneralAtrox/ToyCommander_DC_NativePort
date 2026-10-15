#include "game.h"

/* Returns the free space in bytes on the VMU in the given drive. */
s32 Menu_VmuFreeBytes(s32 drive)
{
    return Vmu_GetFreeBytes(drive);
}
