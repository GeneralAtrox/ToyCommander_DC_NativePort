#include "game.h"

/* Returns whether the named file exists on the given VMU drive. */
s32 Menu_VmuFileExists(s32 drive, const char *name)
{
    return Vmu_FileExists(drive, name);
}
