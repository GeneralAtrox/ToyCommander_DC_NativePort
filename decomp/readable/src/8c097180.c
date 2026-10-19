#include "game.h"

/* Closes an open GD file system handle. */
void fn_8c097180(u32 param_r4)
{
    GDFS file = (GDFS)(uintptr_t)param_r4;

    gdFsClose(file);
}
