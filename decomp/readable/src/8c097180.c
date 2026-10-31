#include "game.h"

/* Closes an open GD file system handle. */
void Gd_FileClose(u32 fileHandle)
{
    GDFS file = (GDFS)(uintptr_t)fileHandle;

    gdFsClose(file);
}
