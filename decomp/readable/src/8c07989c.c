#include "game.h"

/* Adds a text item to a window: a grid cell rectangle, the text, and the colours
 * (the normal colour and the focus colour, each in its pressed and its normal slot). */
void Lib_WindowAddTextItem(LibWindow *window, s32 id, s32 col, s32 row, s32 cols, s32 rows, u32 flags, const char *text, u32 color, u32 focusColor)
{
    LibWinItem *item;

    item = Lib_WindowAddItem(window, col, row, cols, rows);
    item->style = flags;
    Lib_WinItemSetText(item, text);
    item->id = id;
    item->type = LIB_ITEM_TEXT;
    item->color = color;
    item->color_normal = color;
    item->color2 = focusColor;
    item->color2_normal = focusColor;
}
