#include "game.h"

/* Sets up the shared menu world: its heap and scratch buffers, the spawned entities and the menu scene.
 * Returns 0 when the resource buffer cannot be made or the menu scene does not load, else 1. */
s32 Menu_InitWorld(void)
{
    GameWorld *world;
    u8 *heap;
    u32 *words;
    s32 allocated;
    s32 loaded;
    s32 i;

    g_world = &g_sharedWorld;
    g_slotPool = &g_sharedWorld.slot_pool;
    world = g_world;
    words = (u32 *)world;
    for (i = 0; i < 3; i++) {
        g_sharedWorldHead[i] = words[i];
    }

    Cheat_ClearInput();
    World_ResetEntityLists();

    allocated = ResBuf_Init(0x004f5880);
    if (allocated == 0) {
        Debug_Fatalf(g_strMenuSource, 0x8d, g_strNoResourceMemory);
        return 0;
    }
    g_memAllocated += (u32)allocated;

    /* Scene_LoadFile is declared void, but the original tests the value it returns. */
    loaded = ((s32 (*)(const char *, s32))Scene_LoadFile)(g_strMenuGhq, 1);
    if (loaded == 0) {
        return 0;
    }

    g_sceneFileFilter = g_strGhqFilter;
    Hud_LoadAnimTexture();

    world = g_world;
    heap = world->mem.heap;
    world->mem.heap_mark = heap;
    world->mem.heap_cur = heap;
    g_scratchCur = heap;
    g_scratchBase = heap;

    world->mem.buffer_d8_cur = World_SpawnEntities(0.0f, 0.0f, 0.0f);
    World_SetupDefaultProjection();
    Scripts_StartAll();

    g_gameFlags = (g_gameFlags | GAME_FLAG_SHARED_WORLD) & ~GAME_FLAG_SCENE_NONE;
    return 1;
}
