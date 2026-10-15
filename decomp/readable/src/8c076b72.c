#include "game.h"

/* True for a zero or a denormal (the FPU runs with FPSCR.DN=1, so both compare equal to 0.0). */
static u32 fcmp_eq_zero(f32 x)
{
    union {
        f32 f;
        u32 u;
    } bits;
    bits.f = x;
    return ((bits.u & 0x7f800000u) == 0u) ? 1u : 0u;
}

/* Lays out a list box item: how many columns and rows fit its rectangle, the page size, the selection
 * and scroll position clamped to the entries, and the scroll range. The list view (item->data) holds
 * texts at +0x04, count at +0x0c, cursor and anchor at +0x10/+0x14, scroll_top at +0x18, page_size at
 * +0x1c, columns at +0x20, rows at +0x24 and column_width at +0x28. */
void Lib_ListBoxLayout(LibWindow *window, LibWinItem *item)
{
    u8 *list;
    s32 *count;
    s32 *cursor;
    s32 *anchor;
    s32 *scroll_top;
    s32 *page_size;
    s32 *columns;
    s32 *rows;
    f32 *column_width;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 text_width;
    s32 fit_cols;
    s32 fit_rows;
    s32 page;
    s32 max_scroll;

    list = (u8 *)item->data;
    if (list == NULL) {
        return;
    }

    count = (s32 *)(list + 0x0c);
    cursor = (s32 *)(list + 0x10);
    anchor = (s32 *)(list + 0x14);
    scroll_top = (s32 *)(list + 0x18);
    page_size = (s32 *)(list + 0x1c);
    columns = (s32 *)(list + 0x20);
    rows = (s32 *)(list + 0x24);
    column_width = (f32 *)(list + 0x28);

    Lib_WindowItemGetRect(item, &x0, &y0, &x1, &y1);

    if ((item->style & LIB_ITEM_STYLE_COLUMNS) != 0u) {
        text_width = Lib_ListBoxTextWidth(*(const char ***)(list + 0x04), *count);
        *column_width = text_width;
        if (fcmp_eq_zero(text_width) != 0u) {
            *column_width = (x1 - x0) - 2.0f;
        }
        fit_cols = sh4_ftrc(((x1 - x0) - 4.0f) / *column_width);
        *columns = fit_cols;
        /* Several columns only stay if the rows fit the entries; otherwise a single column. */
        if (fit_cols < 2 || sh4_ftrc(((y1 - y0) - 4.0f) / (g_defaultFont.glyph_h + 2.0f)) >= *count) {
            *column_width = (x1 - x0) - 2.0f;
            *columns = 1;
        }
    } else {
        *column_width = (x1 - x0) - 2.0f;
        *columns = 1;
    }

    fit_rows = sh4_ftrc(((y1 - y0) - 2.0f) / (g_defaultFont.glyph_h + 2.0f));
    *rows = fit_rows;
    page = (s32)((u32)*columns * (u32)fit_rows);
    *page_size = page;
    if (page > *count) {
        *page_size = *count;
    }

    if (*cursor >= *count) {
        *cursor = *count - 1;
    }
    if (*cursor < 0) {
        *cursor = 0;
    }
    if (*anchor >= *count) {
        *anchor = *count - 1;
    }
    if (*anchor < 0) {
        *anchor = 0;
    }

    max_scroll = (s32)((u32)*count - (u32)*page_size);
    if (*scroll_top > max_scroll) {
        *scroll_top = max_scroll;
    }

    Lib_WindowSetScrollRange(window, item->id, 1, 0, max_scroll);
}
