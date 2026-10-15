#include "game.h"

/* Hands the file path and flag straight to the file loader. */
void Scene_LoadFile(const char *path, s32 flag)
{
    (void)Ghq_LoadScene(path, (u32)flag);
}
