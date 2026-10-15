#include "game.h"

/* Sets the colour of the overlay font's glyphs; with no overlay font, the builtin font is used. */
static void TextBox_SetOverlayColor(u32 color)
{
    TextFont *font = g_overlayFont;

    if (font == NULL) {
        font = &g_defaultTextFont;
    }
    font->color = color;
}

/* Draws every laid-out word of the text box in its own colour, each with a shadow offset down and to the left. */
void TextBox_Draw(void)
{
    s32 i;

    Font_Select(g_overlayFont, g_textBoxScale, 0.0f, 0.0f);

    for (i = 0; i < g_textBoxWordCount; i++) {
        TextWord *word = &g_textWords[i];

        TextBox_SetOverlayColor(word->color);
        Font_DrawText(word->text, word->x, word->y, 0.98999995f);

        TextBox_SetOverlayColor(TEXTBOX_COLOR_SHADOW);
        Font_DrawText(word->text, word->x - 3.0f, word->y + 3.0f, 0.97999996f);
    }
}
