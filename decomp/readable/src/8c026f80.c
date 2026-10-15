#include "game.h"

/* Frees the loaded level's scene. The level world and its slot pool are made current while the scene is freed,
 * then the previous world and slot pool are restored. */
void Scene_UnloadLevel(void)
{
    SlotPool *saved_slot_pool;
    GameWorld *saved_world;

    if (g_loadedScenePath[0] == 0) {
        return;
    }

    saved_slot_pool = g_slotPool;
    saved_world = g_world;
    g_slotPool = WORLD_SLOT_POOL(&g_levelWorld);
    g_world = &g_levelWorld;
    Ghq_FreeScene();
    g_loadedScenePath[0] = 0;
    g_slotPool = saved_slot_pool;
    g_world = saved_world;
}
