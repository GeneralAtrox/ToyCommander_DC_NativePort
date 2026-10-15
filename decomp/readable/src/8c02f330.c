#include "game.h"

/* One line of the pad message: shadowed text centred at x = 320, at height y. */
static void draw_pad_line(const char *text, f32 y)
{
    Menu_DrawShadowText(text, 0, 1u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1, 1.0f, 320.0f, y, 0.9999f);
}

/* Draws the pad-missing box every frame; its message blinks (shown while g_gameTime bit 0x200 is set). */
void Menu_DrawPadMissing(void)
{
    Draw_BeginFlatAlpha();
    Draw_FlatRect(0x7fff0000u, 90.0f, 100.0f, 550.0f, 380.0f, 0.99969995f);

    if ((g_gameTime & 0x200u) == 0u) {
        return;
    }

    if (g_padUnsupported != 0u) {
        draw_pad_line(g_textStrings[0x1eb], 200.0f);
        return;
    }

    draw_pad_line(g_textStrings[0x1d5], 150.0f);
    draw_pad_line(g_textStrings[0x1d6], 200.0f);
    draw_pad_line(g_textStrings[0x1d7], 250.0f);
    draw_pad_line(g_textStrings[0x1d8], 300.0f);
}
