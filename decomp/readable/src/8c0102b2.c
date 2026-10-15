#include "game.h"

/* Releases the level's world memory and the loaded scene, then shuts the sprite system down. */
u32 World_FreeLevel(void)
{
    g_world = &g_levelWorld;
    g_slotPool = &g_levelWorld.slot_pool;

    World_FreeHeap();
    World_FreeGrid();
    World_FreeBufferD8();
    World_FreeBufferE4();

    if (g_loadedScenePath[0] != 0) {
        Ghq_FreeScene();
        g_loadedScenePath[0] = 0;
    }

    SpriteSys_Shutdown();
    return 1;
}
