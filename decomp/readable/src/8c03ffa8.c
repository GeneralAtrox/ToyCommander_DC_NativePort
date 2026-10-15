#include "game.h"

/* The viewport a player's camera uses: the player's own view in two-player mode, the first viewport when the
 * single-view flag is set, otherwise the active viewport, or the fallback when there is none. */
Viewport *Viewport_ForPlayer(s32 player, Viewport *fallback)
{
    Viewport *active;

    if (g_gameMode == GAME_MODE_PLAYER_VIEWS) {
        /* Viewport_GetPlayer receives the fallback in r5 as well as the player in r4. */
        sh4_set_r(5, (u32)(uintptr_t)fallback);
        return Viewport_GetPlayer(player);
    }
    if (g_useFirstViewport != 0) {
        return &g_viewports[0];
    }
    active = g_activeViewport;
    if (active != NULL) {
        return active;
    }
    return fallback;
}
