#include "game.h"

/* Sets the clip rectangle to the whole screen and passes it to g_clipRectFn. */
static void Window_ClipToScreen(void)
{
    f32 maxX = g_screenWidth - 1.0f;
    f32 maxY = g_screenHeight - 1.0f;

    g_clipMinX = 0.0f;
    g_clipMinY = 0.0f;
    g_clipMaxX = maxX;
    g_clipMaxY = maxY;
    g_clipRectFn(0, 0, (s32)sh4_ftrc(maxX), (s32)sh4_ftrc(maxY));
}

/* Draws a window: its depth range, the bevelled box behind it, then each visible item in three passes (frame,
 * contents, custom drawer), then the grip box. Returns the bottom of the window's rectangle plus one. */
f32 Lib_WindowDraw(LibWindow *window)
{
    u32 box_style;
    LibWinItem *items;
    LibWinItem *item;
    s32 count;
    s32 i;

    g_spriteDepthNoAlpha = window->depth[0];
    g_spriteDepthAlpha = window->depth[1];
    Window_ClipToScreen();

    if ((window->style & LIB_WINDOW_STYLE_NO_BOX) == 0) {
        box_style = window->style;
        if (box_style & LIB_WINDOW_STYLE_INVERT) {
            box_style ^= LIB_BEVEL_SUNKEN;
        }
        if ((box_style & LIB_WINDOW_STYLE_NO_HEADER) == 0) {
            PvrHeader_Submit(&g_pvrHeaders[4]);
        }
        Lib_DrawBevelBox(box_style & LIB_BEVEL_STYLE_MASK, window->color,
                         window->rect[0], window->rect[1], window->rect[2], window->rect[3]);
    }

    count = window->item_count;
    items = window->items;
    for (i = 0; i < count; i++) {
        item = &items[i];
        if (item->state & LIB_ITEM_STATE_VISIBLE) {
            if (window == g_libWindowTop) {
                Lib_WindowDrawFocus(window);
            }
            Window_ClipToScreen();
            Lib_WindowDrawItemFrame(item, 0u);
        }
    }

    items = window->items;
    for (i = 0; i < count; i++) {
        item = &items[i];
        if (item->state & LIB_ITEM_STATE_VISIBLE) {
            Window_ClipToScreen();
            Lib_WindowDrawItemContent(item, 0u);
        }
    }

    items = window->items;
    for (i = 0; i < count; i++) {
        item = &items[i];
        if (item->state & LIB_ITEM_STATE_VISIBLE) {
            Lib_WindowDrawItemCustom(window, item);
        }
    }

    if (window->style & LIB_WINDOW_STYLE_SKIN) {
        Lib_WindowDrawGripBox(window);
    }

    return window->rect[3] + 1.0f;
}
