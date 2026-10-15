#include "game.h"

/* Time-attack HUD: the viewport's elapsed time as m'ss"cc, drawn at the top of the HUD area. A par time that is
 * beaten sets g_parTimeBeaten and plays the cached sound 5. */
static void Hud_DrawTime(Viewport *view)
{
    HudRect *hud = VIEWPORT_HUD(view);
    LevelRecord *record;
    char text[32];
    u32 now;
    u32 elapsed;
    u32 minutes;
    u32 seconds;
    u32 centis;

    if (view->time_118 == 0u) {
        return;
    }
    if (view->time_11c != 0u) {
        now = view->time_11c;
    } else {
        now = g_gameTime;
    }
    elapsed = now - view->time_118;

    Time_SplitMs(elapsed, &minutes, &seconds, &centis);
    sprintf(text, (const char *)g_sceneDirPrefix + 0x24, minutes, seconds, centis);

    if (g_parTimeBeaten == 0u) {
        record = &g_levelRecords[g_sceneIndex];
        if (record->par_time != 0 && elapsed > (u32)record->par_time) {
            g_parTimeBeaten = 1u;
            Menu_PlayCachedSound(5);
        }
    }

    Menu_DrawShadowText(text, 0, 0u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 0,
                        0.59999996f, hud->right - 90.0f, hud->top + 100.0f,
                        g_spriteDepthNoAlpha - 0.1002f);
}

/* Team-game HUD: the viewport's score with the team's icon (a panel sprite) above it. The score is the
 * player's team value in the team modes 0..2 and 0 in any other mode. */
static void Hud_DrawScore(Viewport *view, s32 player)
{
    HudRect *hud = VIEWPORT_HUD(view);
    Entity *followed = view->followed;
    SpriteTexture *icon;
    char text[32];
    u32 teamValue;
    u32 score = 0u;
    u32 hudTeam;
    u32 slot = 0u;
    u32 color = 0xffffffffu;

    teamValue = (u32)g_gameValues[g_playerSetups[player].team];

    if (g_teamGame == 0) {
        score = teamValue;
        slot = 0u;
    } else if (g_teamGame == 1) {
        score = teamValue;
        hudTeam = (u32)g_hudTeam;
        if ((u32)ENTITY_UNIT(followed)->team == hudTeam) {
            slot = 1u;
        } else {
            slot = 2u;
            if (hudTeam != 8u) {
                color = g_teamColors[hudTeam];
            }
        }
    } else if (g_teamGame == 2) {
        score = teamValue;
        slot = 3u;
    }

    icon = g_hudIconTextures[slot];
    if (icon != NULL && (slot != 1u || (g_gameTime & 0x100u) != 0u)) {
        Menu_DrawSprite(&g_menuPanelSprite, icon, color, 0,
                        hud->right - 90.0f, hud->top, hud->right - 70.0f, hud->top + 20.0f,
                        0.99899995f);
    }

    sprintf(text, g_strIntFmt, score);
    Menu_DrawShadowText(text, 0, 0u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 0,
                        0.7f, hud->right - 68.0f, hud->top, 0.99899995f);
}

/* Draws the HUD time or score of a player's viewport. */
void Hud_DrawTimeOrScore(s32 player)
{
    Viewport *view = &g_viewports[player];

    if ((view->flags & VIEWPORT_IN_USE) == 0u) {
        return;
    }
    if (g_sceneIsGroup9 == 0u) {
        Hud_DrawTime(view);
    } else {
        Hud_DrawScore(view, player);
    }
}
