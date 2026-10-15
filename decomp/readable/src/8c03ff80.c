#include "game.h"

/* Returns the n-th viewport (in g_viewports order) that has VIEWPORT_PLAYER set, or 0 if there are not that many. */
Viewport *Viewport_GetPlayer(s32 n)
{
    s32 player_count = 0;
    s32 i;

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        if ((g_viewports[i].flags & VIEWPORT_PLAYER) != 0) {
            if (player_count == n) {
                return &g_viewports[i];
            }
            player_count++;
        }
    }
    return 0;
}
