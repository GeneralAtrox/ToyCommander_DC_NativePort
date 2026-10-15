#include "game.h"

/* Sets or clears GAME_FLAG_SCENE_STARTED in g_gameFlags. */
void Game_SetSceneStarted(s32 on)
{
    if (on != 0) {
        g_gameFlags |= GAME_FLAG_SCENE_STARTED;
    } else {
        g_gameFlags &= ~GAME_FLAG_SCENE_STARTED;
    }
}
