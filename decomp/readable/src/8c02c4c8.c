#include "game.h"

/* Draws one option of a menu: a panel sized to the widest label, with the selected label on it in orange. The
 * option that is the overlay's selected button also publishes its slider (range and value) and sets the
 * MENU_FLAG_OPTION_SELECTED flag. */
void Menu_DrawOptionSelector(s32 *value, s32 count, const char **labels, s32 button, f32 x, f32 y, f32 scale)
{
    SpriteTexture *panel_texture;
    TextFont *font;
    f32 pad;
    f32 right;
    f32 max_width;
    f32 box_left;
    f32 text_x;
    f32 text_center_x;
    f32 text_y;
    s32 i;

    panel_texture = g_menuPanelSprite.texture;
    pad = scale * 32.0f;
    sh4_set_r(14, sh4_r(14));
    Menu_DrawSprite(&g_menuPanelSprite, panel_texture, 0xffffffffu, 0, x, y, x - pad, y + pad, 0.98999995f);

    right = x - pad;
    font = g_overlayFont;
    Font_Select(font, scale, 0.0f, 0.0f);

    max_width = 0.0f;
    for (i = 0; i < count; i++) {
        f32 width = Font_GetTextWidth(labels[i]);

        if (width > max_width) {
            max_width = width;
        }
    }

    box_left = right - scale * 20.0f - max_width;
    sh4_set_r(14, sh4_r(14));
    Menu_DrawSprite(&g_menuPanelSprite, panel_texture, 0xffffffffu, 0, box_left - pad, y, box_left, y + pad, 0.98999995f);

    text_x = box_left + scale * 10.0f;
    text_center_x = text_x + 0.5f * (right - text_x);
    text_y = y + 3.0f;

    Font_SetColor(font, 0xffff6600u);
    Font_DrawTextRotated(0, TEXT_ALIGN_CENTER_X, labels[*value], text_center_x, text_y, 0.98999995f);

    if (g_overlaySelectedButton == button) {
        g_menuSliderRange = count;
        g_menuSliderValue = value;
        g_menuFlags |= MENU_FLAG_OPTION_SELECTED;
    }
}
