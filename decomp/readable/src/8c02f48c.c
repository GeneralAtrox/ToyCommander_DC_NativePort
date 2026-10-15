#include "game.h"

/* Draws one player's HUD card: a gradient panel, the player's menu icon on a turntable between two panel sprites,
 * the caption, and the cursor input that cycles the icon or confirms it. */
void Hud_DrawPlayerCard(s32 player)
{
    Viewport *vp = &g_viewports[player];
    PlayerSetup *setup = &g_playerSetups[player];
    s32 *icon_index = (s32 *)((u8 *)setup + 0x04);   /* PlayerSetup +0x04: the menu icon shown */
    u32 *confirmed = (u32 *)((u8 *)setup + 0x14);    /* PlayerSetup +0x14: set when the icon is chosen */
    u32 *highlighted = (u32 *)((u8 *)setup + 0x24);  /* PlayerSetup +0x24: nonzero = highlighted palette */
    MenuIconNode *icon;
    RigidBody *body;
    InputMap *input;
    u32 pressed;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 mid_y;
    f32 margin = 0.0f;
    f32 card_left;
    f32 card_right;
    f32 sprite_top;
    f32 sprite_bottom;
    u32 grad_top;
    u32 grad_mid;
    u32 grad_bottom;

    left = (f32)vp->screen_x;
    top = (f32)vp->screen_y;
    right = left + (f32)vp->screen_w;
    bottom = top + (f32)vp->screen_h;
    mid_y = top + 100.0f;

    if (*highlighted != 0u) {
        grad_top = 0xffb9bcdcu;
        grad_mid = 0xff1031c9u;
        grad_bottom = 0xff04192eu;
    } else {
        grad_top = 0xffff1414u;
        grad_mid = 0xff961404u;
        grad_bottom = 0xff2e1904u;
    }
    Draw_GouraudRect(grad_top, grad_top, grad_mid, grad_mid, left, top, right, mid_y, 1e-05f);
    Draw_GouraudRect(grad_mid, grad_mid, grad_bottom, grad_bottom, left, mid_y, right, bottom, 1e-05f);
    Menu_SetupLight(0x2aaa);

    icon = &g_menuIconNodes[*icon_index];
    Menu_SetPerspective(sh4_ftrc(left), sh4_ftrc(top), sh4_ftrc(right - left), sh4_ftrc(bottom - top), 4000);
    Mat3_SetRotY(&icon->node.xform.rot, (s32)(50u * g_gameTime));
    Vec3_SetAll(&icon->node.xform.pos, 0.0f);
    Camera_SetOrbit(&icon->node.xform.pos, 4000, 0, 0, 300.0f);
    icon->node.xform.pos.y = -20.0f;
    MeshNode_DrawShared(&icon->node, NULL);

    if (g_viewCount < 3) {
        margin = 100.0f;
    }
    card_left = left + margin;
    card_right = right - margin;
    sprite_top = top + 90.0f;
    sprite_bottom = top + 150.0f;
    Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, 0xffffffffu, 0,
                    card_left + 30.0f, sprite_top, card_left + 60.0f, sprite_bottom, 0.98999995f);
    Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, 0xffffffffu, 0,
                    card_right - 30.0f, sprite_top, card_right - 60.0f, sprite_bottom, 0.98999995f);

    Menu_SetPerspective((s32)((u32)sh4_ftrc(right) - 145u), (s32)((u32)sh4_ftrc(bottom) - 100u), 90, 90, 4000);
    Menu_SetupLight(0x5555);

    body = g_menuActors.body_a;
    if (body == NULL) {
        return;
    }
    Vec3_SetAll(&body->xform.pos, 0.0f);
    Camera_SetOrbit(&body->xform.pos, 10000, 32767, 0, 40.0f);
    Anim_Advance((MeshNode *)body, g_gameTime);
    MeshNode_DrawShared((MeshNode *)body, ANIM_CTRL_POSES(g_menuActors.ctrl_a));

    Menu_DrawShadowText(g_textStrings[409], 0, 1u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1, 0.59999996f,
                        right - 100.0f, bottom - 30.0f, 0.98999995f);

    input = VIEWPORT_INPUT_MAP(vp);
    pressed = input->pressed;
    if ((pressed & 0x10u) != 0u) {
        Menu_PlayCachedSound(1);
        *confirmed = 1u;
        *highlighted = 0u;
        return;
    }
    if ((pressed & 0x1100u) != 0u) {
        Menu_PlayCachedSound(0);
        if (*icon_index > 0) {
            *icon_index = *icon_index - 1;
        } else {
            *icon_index = MENU_ICON_COUNT - 1;
        }
        return;
    }
    if ((pressed & 0x2200u) == 0u) {
        return;
    }
    Menu_PlayCachedSound(0);
    if (*icon_index >= MENU_ICON_COUNT - 1) {
        *icon_index = 0;
    } else {
        *icon_index = *icon_index + 1;
    }
}
