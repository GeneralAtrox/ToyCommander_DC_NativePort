#include "game.h"

/* Stamps the current game time into the player's viewport (time_118). Without g_sceneIsGroup9 the viewport comes
 * from Viewport_ForPlayer; with it, the player's entry in g_viewports is used directly. */
void Viewport_StampTime118(s32 player, Viewport *fallback)
{
    Viewport *view;

    if (player < 0 || player >= VIEWPORT_COUNT) {
        return;
    }
    if (g_sceneIsGroup9 == 0) {
        view = ((Viewport *(*)(s32, Viewport *))Viewport_ForPlayer)(player, fallback);
    } else {
        view = &g_viewports[player];
    }
    view->time_118 = g_gameTime;
}
