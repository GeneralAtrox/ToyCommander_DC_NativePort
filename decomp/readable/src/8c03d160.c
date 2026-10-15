#include "game.h"

/* Resets every viewport slot for a new scene, then marks the viewports in use: the demo's player views,
 * or the first or active viewport otherwise. */
void Viewports_Reset(void)
{
    s32 i;
    Viewport *vp;
    const DemoHeader *demo;

    if (g_gameMode == GAME_MODE_PLAYER_VIEWS) {
        g_viewCount = g_demoData->player_count;
    } else {
        g_viewCount = 0;
    }

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        vp = &g_viewports[i];
        vp->followed = NULL;
        vp->follow_mode = 0;
        vp->unit_count = 0;
        memset(vp->units, 0, sizeof(vp->units));
        vp->time_118 = 0;
        vp->time_11c = 0;
        vp->hud_off = 0;
        Mat3_SetScale(&vp->cam_xf.rot, 1.0f);
        vp->cam_xf.pos.x = 0.0f;
        vp->cam_xf.pos.z = 0.0f;
        vp->cam_xf.pos.y = 0.0f;
        Viewport_ResetCamera(vp);

        if (g_sceneIsGroup9 == 0) {
            vp->flags &= ~VIEWPORT_IN_USE;
        } else {
            vp->flags &= ~(VIEWPORT_FLAG_2 | VIEWPORT_PLAYER);
            if ((vp->flags & VIEWPORT_ACTIVE) != 0) {
                g_viewCount++;
            }
        }
    }

    if (g_sceneIsGroup9 != 0) {
        return;
    }

    if (g_gameMode == GAME_MODE_PLAYER_VIEWS) {
        demo = g_demoData;
        for (i = 0; i < VIEWPORT_COUNT; i++) {
            if (i < demo->player_count) {
                g_viewports[i].flags |= VIEWPORT_PLAYER;
            }
        }
    } else if (g_useFirstViewport != 0) {
        g_viewports[0].flags |= VIEWPORT_FLAG_2;
        g_viewCount = 1;
    } else if (g_activeViewport != NULL) {
        g_activeViewport->flags |= VIEWPORT_ACTIVE;
        g_viewCount = 1;
    }
}
