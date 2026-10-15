#include "game.h"

/* Viewport_ForPlayer takes the player first, then fallback; game.h declares the parameters the other way round. */
typedef Viewport *(*ViewportForPlayerFn)(s32 player, Viewport *fallback);

/* Stamps the current game time into the viewport of a player (0..3). The viewport comes from
 * Viewport_ForPlayer unless the group 9 scene uses the fixed g_viewports table. */
void Viewport_StampTime11C(s32 player, Viewport *fallback)
{
    Viewport *view;

    if (player < 0 || player >= VIEWPORT_COUNT) {
        return;
    }

    if (g_sceneIsGroup9 == 0) {
        view = ((ViewportForPlayerFn)Viewport_ForPlayer)(player, fallback);
    } else {
        view = &g_viewports[player];
    }

    view->time_11c = g_gameTime;
}
