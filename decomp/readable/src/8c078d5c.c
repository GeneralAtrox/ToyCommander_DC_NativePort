#include "game.h"

/* The 32-bit pattern of a float, as it sits in a stack word. */
static u32 float_bits(f32 value)
{
    return *(const u32 *)&value;
}

/* Draws a list box item: the highlight box behind the selected row (style 0x10000), then the visible rows of
 * entry text, going down the rows and on into further columns when LIB_ITEM_STYLE_COLUMNS is set. */
void Lib_WindowDrawListBox(LibWinItem *item, const f32 *rect)
{
    LibListView *view;
    u32 *entries;
    u32 *entry;
    u32 *colors;
    s32 index;
    s32 count;
    s32 selected;
    s32 highlight;
    u32 text;
    f32 entry_width;
    f32 right;
    f32 bottom;
    f32 box_x0;
    f32 box_y0;
    f32 box_x1;
    f32 box_y1;
    s32 text_x;
    s32 text_y;
    s32 top_y;
    s32 row_step;
    s32 col_step;
    s32 bottom_limit;
    s32 right_limit;

    /* The box corners stay zero until the first highlight is drawn; Text_Printf's stack words show them. */
    box_x0 = 0.0f;
    box_y0 = 0.0f;
    box_x1 = 0.0f;
    box_y1 = 0.0f;

    view = (LibListView *)item->data;
    if (view == NULL) {
        return;
    }

    right = rect[2];
    bottom = rect[3];
    text_x = sh4_ftrc(rect[0] + 2.0f);
    top_y = sh4_ftrc(rect[1] + 2.0f);
    text_y = top_y;

    index = (s32)*(u32 *)((u8 *)view + 0x18);
    entries = (u32 *)(uintptr_t)*(u32 *)((u8 *)view + 0x04);
    entry = entries + index;
    count = (s32)*(u32 *)((u8 *)view + 0x0c);
    if (index >= count) {
        return;
    }

    for (;;) {
        selected = (s32)*(u32 *)((u8 *)view + 0x10);
        if (index == selected) {
            if ((item->style & 0x10000u) != 0u) {
                box_x0 = (f32)text_x - 3.0f;
                box_y0 = (f32)text_y - 3.0f;
                box_x1 = (f32)text_x + *(f32 *)((u8 *)view + 0x28);
                box_x1 = box_x1 + 1.0f;
                box_y1 = (f32)text_y + g_defaultFont.glyph_h;
                box_y1 = box_y1 + 2.0f;

                if (g_clipMinX > box_x0) {
                    box_x0 = g_clipMinX;
                }
                if (box_x1 > g_clipMaxX) {
                    box_x1 = g_clipMaxX;
                }
                if (g_clipMinY > box_y0) {
                    box_y0 = g_clipMinY;
                }
                if (box_y1 > g_clipMaxY) {
                    box_y1 = g_clipMaxY;
                }

                PvrHeader_Submit(&g_pvrHeaders[4]);
                Lib_DrawBevelBox(0u, *(u32 *)((u8 *)view + 0x2c), box_x0, box_y0, box_x1, box_y1);
            }
            g_textColor = *(u32 *)((u8 *)view + 0x30);
        } else {
            highlight = (s32)*(u32 *)((u8 *)view + 0x14);
            if (highlight == index && (item->style & 0x8000u) != 0u) {
                g_textColor = 0xff000000u;
            } else if (*(u32 *)((u8 *)view + 0x08) != 0u) {
                colors = (u32 *)(uintptr_t)*(u32 *)((u8 *)view + 0x08);
                g_textColor = colors[index];
            } else {
                g_textColor = item->color2;
            }
        }
        g_textOutlineColor = TEXT_NO_OUTLINE;

        text = *entry;
        /* The variable arguments are the function's own words after the format, as the original leaves them. */
        Text_Printf((f32)text_x, (f32)text_y, (const char *)(uintptr_t)text,
                    (u32)(uintptr_t)item, (u32)text_x, (u32)(uintptr_t)entry,
                    float_bits(box_y0), float_bits(box_x1), float_bits(box_y1), float_bits(box_x0));

        row_step = sh4_ftrc(g_defaultFont.glyph_h + 2.0f);
        text_y = text_y + row_step;
        bottom_limit = sh4_ftrc((bottom - g_defaultFont.glyph_h) - 2.0f);
        if (text_y > bottom_limit) {
            if ((item->style & 0x4000u) == 0u) {
                return;
            }
            entry_width = *(f32 *)((u8 *)view + 0x28);
            col_step = sh4_ftrc(entry_width);
            text_x = (s32)((u32)text_x + (u32)col_step + 2u);
            text_y = top_y;
            right_limit = sh4_ftrc((right - entry_width) - 2.0f);
            if (text_x > right_limit) {
                return;
            }
        }

        entry = entry + 1;
        index = index + 1;
        if (index >= (s32)*(u32 *)((u8 *)view + 0x0c)) {
            return;
        }
    }
}
