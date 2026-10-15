#include "game.h"

/* Appends a button item to the window's grid at (col, row) and fills in its id, text and colours. */
void Lib_WindowAddButton(LibWindow *window, s32 id, s32 col, s32 row, s32 cols, s32 rows, u32 style, const char *text, u32 color, u32 focusColor)
{
    LibWinItem *item;

    item = Lib_WindowAddItem(window, col, row, cols, rows);
    /* The style is set before the text: Lib_WinItemSetText reads LIB_ITEM_STYLE_TEXTURED. */
    item->style = style | LIB_BUTTON_STYLE_BITS;
    Lib_WinItemSetText(item, text);

    item->id = id;
    item->type = LIB_ITEM_BUTTON;
    item->color = color;
    item->color_normal = color;
    item->color2 = focusColor;
    item->color2_normal = focusColor;
}
