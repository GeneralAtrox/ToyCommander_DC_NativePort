#include "game.h"

/* Adds a LIB_ITEM_FIELD item to the window and fills in its id, style, text data, maxLength and colours. */
void Lib_WindowAddTextField(LibWindow *window, s32 id, s32 col, s32 row, s32 cols, s32 rows, u32 flags, void *data, s32 maxLength, u32 color, u32 focusColor)
{
    LibWinItem *item;

    item = Lib_WindowAddItem(window, col, row, cols, rows);
    item->id = id;
    item->style = flags;
    item->data = data;
    item->type = LIB_ITEM_FIELD;
    /* the field's maximum length is kept in the mask word */
    item->mask = (u32)maxLength;
    item->texture = NULL;
    item->color = color;
    item->color_normal = color;
    item->color2 = focusColor;
    item->color2_normal = focusColor;
}
