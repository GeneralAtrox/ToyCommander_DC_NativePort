#include "game.h"

/* The bit pattern of a float, for a variadic argument. */
static u32 f32_bits(f32 value)
{
    union {
        f32 f;
        u32 u;
    } bits;

    bits.f = value;
    return bits.u;
}

/* Draws the visible entries of a list box item: one text line per entry, in columns of rows when the item
 * has LIB_ITEM_STYLE_COLUMNS. The selected entry gets a bar behind it. */
void Lib_WindowDrawListBox(LibWinItem *item, const f32 *rect)
{
    LibListView *list = (LibListView *)item->data;
    s32 left;
    s32 top;
    s32 y;
    s32 index;
    s32 row_step;
    s32 column_step;
    s32 bottom_limit;
    s32 right_limit;
    /* The selection bar rectangle. It is kept across rows: the last one drawn is still passed on to Text_Printf. */
    f32 x0 = 0.0f;
    f32 y0 = 0.0f;
    f32 x1 = 0.0f;
    f32 y1 = 0.0f;

    if (list == NULL) {
        return;
    }

    left = sh4_ftrc(rect[0] + 2.0f);
    top = sh4_ftrc(rect[1] + 2.0f);
    y = top;

    index = list->first_visible;
    if (index >= list->count) {
        return;
    }

    for (;;) {
        if (index == list->selected) {
            if ((item->style & 0x10000u) != 0u) {
                x0 = (f32)left - 3.0f;
                y0 = (f32)y - 3.0f;
                x1 = (f32)left + list->bar_width + 1.0f;
                y1 = (f32)y + g_defaultFont.glyph_h + 2.0f;

                if (g_clipMinX > x0) {
                    x0 = g_clipMinX;
                }
                if (x1 > g_clipMaxX) {
                    x1 = g_clipMaxX;
                }
                if (g_clipMinY > y0) {
                    y0 = g_clipMinY;
                }
                if (y1 > g_clipMaxY) {
                    y1 = g_clipMaxY;
                }

                PvrHeader_Submit(&g_pvrHeaders[4]);
                Lib_DrawBevelBox(0u, list->bar_color, x0, y0, x1, y1);
            }
            g_textColor = list->selected_text_color;
        } else {
            if (list->cursor == index && (item->style & 0x8000u) != 0u) {
                g_textColor = 0xff000000u;
            } else if (list->text_colors != NULL) {
                g_textColor = list->text_colors[index];
            } else {
                g_textColor = item->color2;
            }
        }

        g_textOutlineColor = TEXT_NO_OUTLINE;
        Text_Printf((f32)left, (f32)y, list->texts[index],
                    (u32)(uintptr_t)item, (u32)left, (u32)(uintptr_t)(list->texts + index),
                    f32_bits(y0), f32_bits(x1), f32_bits(y1), f32_bits(x0), 0u, 0u, 0u);

        row_step = sh4_ftrc(g_defaultFont.glyph_h + 2.0f);
        y += row_step;
        bottom_limit = sh4_ftrc(rect[3] - g_defaultFont.glyph_h - 2.0f);

        if (y > bottom_limit) {
            if ((item->style & 0x4000u) == 0u) {
                return;
            }
            column_step = sh4_ftrc(list->bar_width);
            left = left + column_step + 2;
            y = top;
            right_limit = sh4_ftrc(rect[2] - list->bar_width - 2.0f);
            if (left > right_limit) {
                return;
            }
        }

        index++;
        if (index >= list->count) {
            return;
        }
    }
}
