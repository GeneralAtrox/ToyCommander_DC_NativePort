#include "game.h"

/* Draws the HUD card of one player: the two coloured panels, the spinning menu icon, the panel sprites,
 * the player's name, and the animated actor, then moves the player's choice from the pad. */
void Hud_DrawPlayerCard(s32 player)
{
    Viewport *vp = &g_viewports[player];
    PlayerSetup *setup = &g_playerSetups[player];
    MenuIconNode *icon;
    RigidBody *actor;
    InputMap *input_map;
    u32 top_argb;
    u32 mid_argb;
    u32 bottom_argb;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 split_y;
    f32 inset;
    f32 card_left;
    f32 card_top;
    f32 card_bottom;
    f32 card_right;

    left = (f32)vp->screen_x;
    top = (f32)vp->screen_y;
    right = left + (f32)vp->screen_w;
    bottom = top + (f32)vp->screen_h;

    if (setup->blue_panel != 0) {
        top_argb = 0xffb9bcdcu;
        mid_argb = 0xff1031c9u;
        bottom_argb = 0xff04192eu;
    } else {
        top_argb = 0xffff1414u;
        mid_argb = 0xff961404u;
        bottom_argb = 0xff2e1904u;
    }

    split_y = top + 100.0f;
    Draw_GouraudRect(top_argb, top_argb, mid_argb, mid_argb, left, top, right, split_y, 1e-5f);
    Draw_GouraudRect(mid_argb, mid_argb, bottom_argb, bottom_argb, left, split_y, right, bottom, 1e-5f);

    Menu_SetupLight(0x2aaa);

    Menu_SetPerspective((s32)sh4_ftrc(left), (s32)sh4_ftrc(top),
                        (s32)sh4_ftrc(right - left), (s32)sh4_ftrc(bottom - top), 4000);

    icon = &g_menuIconNodes[setup->choice];
    Mat3_SetRotY(&icon->node.xform.rot, (s32)(50u * g_gameTime));
    Vec3_SetAll(&icon->node.xform.pos, 0.0f);
    Camera_SetOrbit(&icon->node.xform.pos, 4000, 0, 0, 300.0f);
    icon->node.xform.pos.y = -20.0f;
    MeshNode_DrawShared(&icon->node, NULL);

    inset = 0.0f;
    if (g_viewCount < 3) {
        inset = 100.0f;
    }

    card_left = left + inset;
    card_top = top + 90.0f;
    card_bottom = top + 150.0f;
    Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, 0xffffffffu, 0,
                    card_left + 30.0f, card_top, card_left + 60.0f, card_bottom, 0.98999995f);

    card_right = right - inset;
    Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, 0xffffffffu, 0,
                    card_right - 30.0f, card_top, card_right - 60.0f, card_bottom, 0.98999995f);

    Menu_SetPerspective((s32)sh4_ftrc(right) - 145, (s32)sh4_ftrc(bottom) - 100, 90, 90, 4000);

    Menu_SetupLight(0x5555);

    actor = g_menuActors.body_a;
    if (actor == NULL) {
        return;
    }

    Vec3_SetAll(&actor->xform.pos, 0.0f);
    Camera_SetOrbit(&actor->xform.pos, 10000, 32767, 0, 40.0f);
    Anim_Advance((MeshNode *)actor, g_gameTime);
    MeshNode_DrawShared((MeshNode *)actor, ANIM_CTRL_POSES((LibAnimCtrl *)g_menuActors.ctrl_a));

    Menu_DrawShadowText(g_textStrings[409], 0, 1, 0xffffe700u, 0xff11429eu, 1,
                        0.59999996f, right - 100.0f, bottom - 30.0f, 0.98999995f);

    input_map = vp->input_map;
    if ((input_map->pressed & 0x10u) != 0u) {
        Menu_PlayCachedSound(1);
        setup->value_14 = 1;
        setup->blue_panel = 0;
        return;
    }

    if ((input_map->pressed & 0x1100u) != 0u) {
        Menu_PlayCachedSound(0);
        if (setup->choice > 0) {
            setup->choice -= 1;
        } else {
            setup->choice = 26;
        }
        return;
    }

    if ((input_map->pressed & 0x2200u) == 0u) {
        return;
    }
    Menu_PlayCachedSound(0);
    if (setup->choice >= 26) {
        setup->choice = 0;
    } else {
        setup->choice += 1;
    }
}
