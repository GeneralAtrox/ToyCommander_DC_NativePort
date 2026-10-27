#include "game.h"

/* Appends a zeroed item to window->items. The item's rectangle comes from a grid cell: the cell is 2 times the
 * default font's glyph size, and the item starts 3 units in from the window's origin. */
LibWinItem *Lib_WindowAddItem(LibWindow *window, s32 col, s32 row, s32 cols, s32 rows)
{
    FontSheet *font = &g_defaultFont;
    f32 glyph_w = font->glyph_w;
    f32 glyph_h = font->glyph_h;
    u32 item_size = (u32)sizeof(LibWinItem);
    s32 span_cols = (cols > 0) ? cols : 1;
    s32 span_rows = (rows > 0) ? rows : 1;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    u32 count;
    u32 new_size;
    LibWinItem *old_items;
    LibWinItem *items;
    LibWinItem *item;

    left = sh4_fmac(2.0f, (f32)col * glyph_w, window->rect[0]) + 3.0f;
    top = sh4_fmac(2.0f, (f32)row * glyph_h, window->rect[1]) + 3.0f;
    right = sh4_fmac(2.0f, (f32)span_cols * glyph_w, left);
    bottom = sh4_fmac(2.0f, (f32)span_rows * glyph_h, top);

    count = (u32)window->item_count + 1u;
    window->item_count = (s32)count;
    old_items = window->items;
    new_size = count * item_size;
    items = (LibWinItem *)Mem_AllocAligned(new_size);
    window->items = items;
    memmove(items, old_items, new_size - item_size);
    Mem_FreeAligned(old_items);

    item = &window->items[window->item_count - 1];
    Mem_Zero(item, item_size);
    item->rect[0] = left;
    item->rect[1] = top;
    item->rect[2] = right;
    item->rect[3] = bottom;
    item->texture = NULL;
    item->draw_fn = NULL;
    item->radio_group = 0u;
    item->state = LIB_ITEM_STATE_VISIBLE;
    return item;
}
