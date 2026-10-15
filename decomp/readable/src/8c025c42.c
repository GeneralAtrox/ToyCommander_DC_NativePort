#include "game.h"

/* Stops the sound and rumble, clears the scene exit codes, and in PVR mode sets the vsync interval to one frame. */
void Game_ResetExitState(void)
{
    Sound_StopAll();
    Rumble_StopAll();

    g_gameFlags &= ~(u32)(GAME_FLAG_EXIT_CODE_2 | GAME_FLAG_EXIT_CODE_3);

    if (g_renderMode == RENDER_MODE_PVR) {
        Gfx_SetVsyncInterval(1);
    }
}
