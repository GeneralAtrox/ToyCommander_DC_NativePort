#include "game.h"

/* Loads a scene file through the GHQ loader and returns its result. */
u32 Scene_LoadFile(const char *path, s32 flag)
{
    return Ghq_LoadScene(path, flag);
}
