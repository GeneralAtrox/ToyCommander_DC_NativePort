#include "game.h"

/* Draws half of each joined player's game value at the top right of their viewport, then the HUD team line. */
void Menu_DrawViewportScores(void)
{
    char text[32];
    s32 player;

    for (player = 0; player < PLAYER_COUNT; player++) {
        PlayerSetup *setup = &g_playerSetups[player];
        Viewport *view = &g_viewports[player];
        f32 y;
        f32 x;

        if (setup->state == 0) {
            continue;
        }
        sprintf(text, g_strIntFmt, g_gameValues[setup->team] / 2);
        y = (f32)view->screen_y;
        y = y + 10.0f;
        x = (f32)view->screen_x + (f32)view->screen_w;
        x = x + -20.0f;
        Menu_DrawShadowText(text, 0, 4, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 0, 0.7f, x, y, 0.99899995f);
    }
    Text_Printf(10.0f, 10.0f, g_strCatTeamFmt, g_hudTeam);
}
