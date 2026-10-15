#include "game.h"

/* Draws the name entry screen: title, panel and keyboard, the cursor and the menu model. */
void NameEntry_Draw(void)
{
    MenuAnimModel *model = &g_menuMainModel;
    const char *title;
    u32 panel_argb;
    u32 cursor_x;
    u32 cursor_y;
    u32 anim_status;
    u32 pose_addr;

    if ((g_menuFlags & MENU_FLAG_NAME_ALT_TEXT) == 0u) {
        Menu_DrawBackdrop();
        title = g_textStrings[450];
        panel_argb = 0x7fffffffu;
    } else {
        title = g_textStrings[440];
        panel_argb = 0x50ffffffu;
    }
    Menu_DrawShadowText(title, 0, 1u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 0,
                        1.0f, 320.0f, 40.0f, 0.99899995f);

    Draw_BeginFlatAlpha();
    Draw_FlatRect(panel_argb, 175.0f, 110.0f, 460.0f, 360.0f, 0.96999997f);

    NameEntry_DrawKeyboard(TEXTBOX_COLOR_SHADOW, TEXTBOX_COLOR_SHADOW, 2.0f, 0.99799997f);
    NameEntry_DrawKeyboard(TEXTBOX_COLOR_DEFAULT, 0xffff6600u, 0.0f, 0.99899995f);
    Menu_SetupLight(0x2aaa);

    /* The keyboard cells are 40 pixels apart; the end key moves the cursor right. */
    cursor_x = (u32)sh4_ftrc((f32)g_nameEntryKeyRow * 40.0f) + 146u;
    if (g_nameEntryKey == NAME_ENTRY_KEY_END) {
        cursor_x += 0x20u;
    }
    cursor_y = (u32)sh4_ftrc((f32)g_nameEntryKeyCol * 40.0f) + 86u;
    Menu_SetPerspective((s32)cursor_x, (s32)cursor_y, 100, 100, 4000);

    Camera_SetOrbit(&model->node.node.xform.pos, 0x3447, 0, 0, 40.0f);

    anim_status = Anim_Advance(&model->node.node, g_gameTime);
    if (g_nameEntryRestartAnim != 0u && (anim_status & 1u) != 0u) {
        g_nameEntryRestartAnim = 0u;
        Menu_StartAnim(&model->node.node, (LibAnimCtrl *)model->ctrl, model->anim_a, g_gameTime);
    }

    /* The pose array is the word at model + 0x98 (a LibAnimCtrl word, not declared yet) plus 8 bytes. */
    pose_addr = *(u32 *)((u8 *)model + 0x98u) + 8u;
    MeshNode_DrawShared(&model->node.node, (JointPose *)(uintptr_t)pose_addr);

    g_menuFlags &= ~MENU_FLAG_NAME_ALT_TEXT;
}
