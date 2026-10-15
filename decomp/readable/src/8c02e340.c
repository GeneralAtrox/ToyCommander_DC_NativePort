#include "game.h"

/* Draws one team score (halved, as text) in the top-left corner of a viewport's screen rectangle. */
static void DrawViewportScore(const Viewport *vp, s32 team, f32 x_pad, f32 y_pad, f32 scale)
{
    char text[16];
    s32 score;
    f32 x;
    f32 y;

    score = g_gameValues[team] / 2;
    sprintf(text, g_strIntFmt, score);

    x = (f32)vp->screen_x + (f32)vp->screen_w;
    x = x + x_pad;
    y = (f32)vp->screen_y + y_pad;

    Menu_DrawShadowText(text, 0, 4, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 0, scale, x, y, 0.99899995f);
}

void Menu_DrawViewportScores(void)
{
    s32 i;
    PlayerSetup *player;
    Viewport *vp;

    for (i = 0; i < PLAYER_COUNT; i++) {
        player = &g_playerSetups[i];
        if (player->state == 0) {
            continue;
        }
        vp = &g_viewports[i];
        if (i == 3) {
            DrawViewportScore(vp, player->team, -20.0f, 10.0f, 0.7f);
        } else {
            DrawViewportScore(vp, player->team, -20.0f, 10.0f, 0.7f);
        }
    }

    Text_Printf(10.0f, 10.0f, g_strCatTeamFmt, g_hudTeam);
}
