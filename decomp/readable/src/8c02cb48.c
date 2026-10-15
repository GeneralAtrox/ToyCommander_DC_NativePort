#include "game.h"

/* One line of player-select text in the menu's default colour, with its shadow. */
static void DrawSelectText(const char *text, u32 align, f32 x, f32 y, f32 scale, f32 depth)
{
    Menu_DrawShadowText(text, 0, align, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1, scale, x, y, depth);
}

/* The panel behind a joined player's icon. */
static void DrawPanel(u32 argb, s32 angle, f32 x0, f32 y0, f32 x1, f32 y1)
{
    Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, argb, angle, x0, y0, x1, y1, 0.98999995f);
}

/* Draws a player who has joined: the panel and icon, the menu figures, then the marks of the
 * four player slots. Returns 0 when a figure body is missing; the screen then ends at once. */
static int DrawJoinedPlayer(PlayerSetup *setup, f32 x, f32 y)
{
    MenuIconNode *icon;
    RigidBody *body;
    f32 panel_x;
    f32 panel_y;
    s32 state;
    s32 j;
    u32 argb;

    state = setup->state;
    icon = &g_menuIconNodes[setup->choice];

    panel_x = x - 20.0f;
    panel_y = y + 185.0f;
    if (state == 2) {
        DrawPanel(0xffffffffu, 0x3fff, panel_x, panel_y - 16.0f, panel_x + 16.0f, panel_y);
    }
    panel_x = panel_x + 16.0f;
    panel_y = panel_y - 52.0f;
    if (state == 2) {
        DrawPanel(0xffffffffu, (s32)0xffffc001u, panel_x, panel_y - 16.0f, panel_x + 16.0f, panel_y);
    }

    panel_x = panel_x + 5.0f;
    panel_y = panel_y - 20.0f;
    Menu_SetPerspective(sh4_ftrc(panel_x), sh4_ftrc(panel_y), 100, 90, 4000);

    Mat3_SetRotY(&icon->node.xform.rot, (s32)(g_gameTime * 50u));
    Vec3_SetAll(&icon->node.xform.pos, 0.0f);
    Camera_SetOrbit(&icon->node.xform.pos, 4000, 0, 0, 200.0f);
    MeshNode_DrawShared(&icon->node, 0);

    if (state == 2) {
        g_menuActors.x = sh4_ftrc(x) + 60;
        g_menuActors.y = sh4_ftrc(y) + 110;
        Menu_SetupLight(0x5555);
        Menu_SetPerspective(g_menuActors.x, g_menuActors.y, 100, 90, 5000);

        body = g_menuActors.body_b;
        if (body == 0) {
            return 0;
        }
        Vec3_SetAll(&body->xform.pos, 0.0f);
        body->xform.pos.x = 5.0f;
        Camera_SetOrbit(&body->xform.pos, 10000, 0x7fff, 0, 40.0f);
        body->xform.pos.x = 10.0f;
        Anim_Advance((MeshNode *)body, g_gameTime);
        MeshNode_DrawShared((MeshNode *)body, ANIM_CTRL_POSES(g_menuActors.ctrl_b));
        DrawSelectText(g_textStrings[410], 0, (f32)(g_menuActors.x + 70), (f32)(g_menuActors.y + 50), 0.54999995f, 0.98999995f);

        g_menuActors.x = sh4_ftrc(x) + 100;
        g_menuActors.y = sh4_ftrc(y) + 70;
        Menu_SetPerspective(g_menuActors.x, g_menuActors.y, 100, 90, 5000);

        body = g_menuActors.body_a;
        if (body == 0) {
            return 0;
        }
        Vec3_SetAll(&body->xform.pos, 0.0f);
        body->xform.pos.x = 2.0f;
        Anim_Advance((MeshNode *)body, g_gameTime);
        MeshNode_DrawShared((MeshNode *)body, ANIM_CTRL_POSES(g_menuActors.ctrl_a));
        DrawSelectText(g_textStrings[409], 0, (f32)(g_menuActors.x + 30), (f32)(g_menuActors.y + 50), 0.54999995f, 0.98999995f);
        DrawPanel(0xffffffffu, 0, x - 20.0f, (y + 55.0f) - 16.0f, (x + 16.0f) - 20.0f, y + 55.0f);
    }

    /* A mark for each player slot; the marks step right along the player's x. */
    for (j = 0; j < PLAYER_COUNT; j++) {
        if (j != setup->team && state > 2) {
            continue;
        }
        argb = (j == setup->team) ? 0xffffffffu : 0xff808080u;
        Menu_DrawSprite(&g_menuMarkSprites[j], g_menuMarkSprites[j].texture, argb, 0, x, y, x + 55.0f, y + 110.0f, 0.98999995f);
        x = x + 59.0f;
    }

    if (state == 2) {
        DrawPanel(0xffffffffu, 0, x + 16.0f, (y + 55.0f) - 16.0f, x, y + 55.0f);
    }
    return 1;
}

/* The player-select screen: the backdrop and the centre disc, then each player slot. The menu
 * actors are moved while joined players are drawn, and put back when the whole screen is drawn. */
void Menu_DrawPlayerSelect(void)
{
    PlayerSetup *setup;
    Viewport *viewport;
    const char *text;
    f32 x;
    f32 y;
    s32 savedX;
    s32 savedY;
    s32 i;
    s32 state;
    s32 blink;

    Vec2 discCenter;

    discCenter = g_playerSelectDiscCenter;
    Draw_DiscOpaque(&discCenter, 0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 300.0f, 400.0f);
    Draw_BeginFlat();
    Draw_FlatRect(0xff000000u, 0.0f, 238.0f, 639.0f, 241.0f, 0.98899996f);
    Draw_FlatRect(0xff000000u, 318.0f, 0.0f, 321.0f, 479.0f, 0.98899996f);

    savedX = g_menuActors.x;
    savedY = g_menuActors.y;
    Menu_SetupLight(0x2aaa);

    for (i = 0; i < PLAYER_COUNT; i++) {
        setup = &g_playerSetups[i];
        viewport = &g_viewports[i];
        x = g_playerSlotX[i];
        y = g_playerSlotY[i];

        /* The active viewport's slot blinks its name. */
        if (g_activeViewport == viewport && (g_gameTime & 0x200u) != 0) {
            DrawSelectText(g_textStrings[424], 1, x + 120.0f, y - 15.0f, 0.7f, 0.99899995f);
        }

        blink = (g_gameTime & 0x200u) != 0;
        state = setup->state;
        if (state == 0) {
            if (blink) {
                if (setup->unknown_18 != 0) {
                    text = g_textStrings[491];
                } else {
                    text = g_textStrings[408];
                }
                DrawSelectText(text, 1, x + 120.0f, y + 80.0f, 0.65f, 0.98999995f);
            }
        } else if (state == 1) {
            if (blink) {
                DrawSelectText(g_textStrings[0], 1, x + 120.0f, y + 80.0f, 0.65f, 0.98999995f);
            }
        } else if (state == 2 || state == 3) {
            if (!DrawJoinedPlayer(setup, x, y)) {
                return;
            }
        }
    }

    g_menuActors.x = savedX;
    g_menuActors.y = savedY;
}
