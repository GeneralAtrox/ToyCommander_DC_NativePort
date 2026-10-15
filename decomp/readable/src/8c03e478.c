#include "game.h"

/* Lays out one viewport. The viewports that take part depend on the game mode: the player views in mode 2, else
 * the scene's viewports (and every one in scene group 9). count, first and last describe the whole layout. */
static void Viewport_LayoutOne(s32 index, Viewport *vp, s32 count, s32 first, s32 last)
{
    if (g_gameMode == GAME_MODE_PLAYER_VIEWS) {
        if ((vp->flags & VIEWPORT_PLAYER) != 0) {
            Viewport_Layout(index, count, first, last, (s32)g_demoData->unknown_08);
        }
    } else if (g_sceneIsGroup9 != 0) {
        Viewport_Layout(index, count, first, last, g_optSplitVertical);
    } else if ((vp->flags & (VIEWPORT_ACTIVE | VIEWPORT_FLAG_2)) != 0) {
        Viewport_Layout(index, count, first, last, g_optSplitVertical);
    }
}

/* Lays out the viewports that take part in the current mode, then (in scene group 9) records the cameras of the
 * active viewports. */
void Viewports_Layout(void)
{
    s32 mode;
    s32 count = 0;
    s32 first = -1;
    s32 last = -1;
    s32 i;
    s32 takes_part;

    /* Count the viewports that take part; remember the first and the last of them. */
    mode = g_gameMode;
    for (i = 0; i < VIEWPORT_COUNT; i++) {
        if (mode == GAME_MODE_PLAYER_VIEWS) {
            takes_part = (g_viewports[i].flags & VIEWPORT_PLAYER) != 0;
        } else {
            takes_part = (g_viewports[i].flags & (VIEWPORT_ACTIVE | VIEWPORT_FLAG_2)) != 0;
        }
        if (takes_part) {
            count += 1;
            if (first == -1) {
                first = i;
            } else {
                last = i;
            }
        }
    }

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        Viewport_LayoutOne(i, &g_viewports[i], count, first, last);
    }

    if (g_sceneIsGroup9 != 0) {
        g_activeViewCamCount = 0;
        for (i = 0; i < VIEWPORT_COUNT; i++) {
            if ((g_viewports[i].flags & (VIEWPORT_ACTIVE | VIEWPORT_PLAYER)) != 0) {
                g_activeViewCams[g_activeViewCamCount] = &g_viewports[i].cam_xf;
                g_activeViewCamCount += 1;
            }
        }
    }
}
