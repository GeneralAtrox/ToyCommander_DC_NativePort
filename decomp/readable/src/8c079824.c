#include "game.h"

/* Sets an item's text. A textured item treats the text as a texture name: it loads the texture, or falls back
 * to the "?" text with the textured bit cleared when the texture does not load. */
void Lib_WinItemSetText(LibWinItem *item, const char *text)
{
    u32 style;
    SpriteTexture *texture;

    item->data = (void *)text;
    style = item->style;
    if ((style & LIB_ITEM_STYLE_TEXTURED) == 0) {
        return;
    }

    Texture_Release((SpriteTexture *)item->texture);
    texture = Texture_Load(text, LIB_WINITEM_TEXTURE_MODE);
    item->texture = texture;
    if (texture == NULL) {
        item->data = (void *)g_strWinItemNoTexture;
        item->style &= ~(u32)LIB_ITEM_STYLE_TEXTURED;
    } else {
        g_displayModeHook2 = Lib_WindowsClampToScreen;
    }
}
