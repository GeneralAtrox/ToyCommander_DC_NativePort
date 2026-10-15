#include "game.h"

/* Ends the current scene: default fog, scene flags cleared, level unloaded if one was running, viewports released
 * unless a group-9 level keeps them, and the player-views mode reset. */
void Scene_Finish(void)
{
    s32 i;

    Fog_ApplyDefault();

    g_gameFlags &= ~GAME_FLAG_SCENE_SET;
    if ((g_gameFlags & GAME_FLAG_SCENE_RUNNING) != 0) {
        Scene_UnloadLevel();
        Ghq_InitSysTextures();
        g_gameFlags &= ~GAME_FLAG_SCENE_RUNNING;
    }

    if (g_sceneIsGroup9 == 0) {
        for (i = 0; i < VIEWPORT_COUNT; i++) {
            g_viewports[i].flags &= ~VIEWPORT_IN_USE;
        }
    }

    if (g_gameMode == GAME_MODE_PLAYER_VIEWS) {
        g_gameMode = 0;
    }
}
