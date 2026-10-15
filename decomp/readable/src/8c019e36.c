#include "game.h"

/* Requests a scene restart: stops paused sound, drops the pause state and unpauses. */
void Game_RequestRestart(void)
{
    Sound_StopPaused();

    if (g_renderMode == RENDER_MODE_PVR) {
        (void)Gfx_SetVsyncInterval(2);
    }

    g_sceneRestartRequest = 1;
    g_gameFlags &= ~GAME_FLAG_PAUSE_APPLIED;

    Game_Unpause();
}
