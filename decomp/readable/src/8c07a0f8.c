#include "game.h"

/* Appends a value item at the grid cell (col, row, cols, rows) of the window. The item shows and writes target
 * through mask, and is drawn in color, or in focusColor when it has the focus. */
void Lib_WindowAddValueItem(LibWindow *window, s32 id, s32 col, s32 row, s32 cols, s32 rows, u32 flags, const char *label, u32 target, u32 mask, u32 color, u32 focusColor)
{
    LibWinItem *item;

    item = Lib_WindowAddItem(window, col, row, cols, rows);
    item->style = flags;
    Lib_WinItemSetText(item, label);
    item->id = id;
    item->type = LIB_ITEM_VALUE;
    item->target = (void *)(uintptr_t)target;
    item->mask = mask;
    item->color = color;
    item->color_normal = color;
    item->color2 = focusColor;
    item->color2_normal = focusColor;
}
