#include "game.h"

/* Releases everything the world owns: level data, shared data, the scene
 * list and the resource buffer, in that order. */
u32 World_FreeAll(void)
{
    World_FreeLevel();
    World_FreeShared();
    ResBuf_Free();
    SceneList_Free();
    return 1;
}
