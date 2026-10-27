#include "game.h"

/* One choice's label: its perspective viewport, then the text with a shadow. */
static void DrawChoiceLabel(s32 index, s32 viewport_x, s32 viewport_y, f32 text_x, f32 text_y, u32 color)
{
    Menu_SetPerspective(viewport_x, viewport_y, 100, 100, 4000);
    Menu_DrawShadowText(g_menuChoiceLabels[index], 0, 1, color, TEXTBOX_COLOR_SHADOW, 1, 0.7f, text_x, text_y,
                        0.98999995f);
}

/* Draws every menu choice: its label, then its mesh copy turned toward the camera. Choices 0 and 1 share the
 * first row (lower when there are only two choices); the others start a second row. The selected choice is drawn
 * in the highlight colour and its mesh is animated. */
void Menu_DrawChoiceIcons(void)
{
    s32 index;

    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);
    Menu_SetupLight(0xaaa9);

    for (index = 0; index < g_menuChoiceCount; index++) {
        MeshNode *node = &g_menuChoiceNodes[index].node;
        TextFont *saved_font = g_overlayFont;
        s32 column = index;
        s32 row_y;
        f32 text_y;
        f32 text_x;
        s32 viewport_x;
        u32 color;

        if (index >= 2) {
            column = index - 2;
            row_y = 250;
            text_y = 310.0f;
        } else if (g_menuChoiceCount == 2) {
            row_y = 175;
            text_y = 235.0f;
        } else {
            row_y = 100;
            text_y = 160.0f;
        }
        viewport_x = 200 * column + 140;
        text_x = sh4_fmac(200.0f, (f32)column, 230.0f);
        if (g_overlaySelectedButton == index) {
            color = 0xffff6600u;
        } else {
            color = TEXTBOX_COLOR_DEFAULT;
        }

        if (g_menuChoiceCount == 2) {
            DrawChoiceLabel(index, viewport_x, row_y, text_x, text_y, color);
        } else {
            DrawChoiceLabel(index, viewport_x, row_y, text_x, text_y, color);
            g_overlayFont = saved_font;
        }

        Camera_SetOrbit(&node->xform.pos, 5000, 28767, 0, 30.0f);
        if (g_overlaySelectedButton == index) {
            Camera_SetOrbit(&node->xform.pos, 5000, 28767, 0, 30.0f);
            Anim_Advance(node, g_gameTime);
            MeshNode_DrawShared(node, ANIM_CTRL_POSES(g_menuChoiceCtrl));
        } else {
            Camera_SetOrbit(&node->xform.pos, 0, 32767, 0, 30.0f);
            MeshNode_DrawShared(node, NULL);
        }
    }
}
