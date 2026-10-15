#include "game.h"

/* Starts a scene: resets the level world and its memory, then, unless this is a reload of the scene already
 * loaded, loads the chosen scene file. */
void Scene_Start(s32 reload)
{
    GameWorld *world;

    g_gameFlags &= ~(GAME_FLAG_EXIT_CODE_2 | GAME_FLAG_EXIT_CODE_3);

    g_slotPool = &g_levelWorld.slot_pool;
    g_world = &g_levelWorld;
    world = g_world;

    world->mem.buffer_d8_cur = world->mem.buffer_d8;
    world->mem.buffer_e4_cur = world->mem.buffer_e4;

    world->target = 0;
    world->arrow_rot_valid = 0;
    world->target_pos = NULL;

    World_ResetEntityLists();
    Light_SetList(NULL);
    World_ResetPools();

    g_substepRemainder = 0;
    if (g_useFirstViewport == 0) {
        Menu_DrawLoadingScreen();
    }

    if (reload == 0 && g_loadedScenePath[0] != 0) {
        Scene_ResetVars();
        Level_Begin();
        return;
    }

    Path_SetExt(g_scenePath, g_sceneFileFilter + 1);
    Ghq_FreeSysTextures();
    if (Ghq_LoadScene(g_scenePath, 0) == 0) {
        Debug_Fatalf(g_strLoadSceneSource, 751, g_strErrLoadBinMission, g_scenePath);
    }

    world = g_world;
    world->mem.buffer_d8_cur = Level_Begin();
    World_InitDefaultProjection();
    Shc_StrCpyUnaligned(g_loadedScenePath, g_scenePath, reload);
}
