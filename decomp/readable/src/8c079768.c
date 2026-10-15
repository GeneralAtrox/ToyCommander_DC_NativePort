#include "game.h"

/* Gives an item's rectangle inset by its frame style; a NULL item gives the whole screen. */
void Lib_WindowItemGetRect(LibWinItem *item, f32 *x0, f32 *y0, f32 *x1, f32 *y1)
{
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    if (item != NULL) {
        left = item->rect[0] + 0.5f;
        top = item->rect[1] + 0.5f;
        right = item->rect[2] + 0.5f;
        bottom = item->rect[3] + 0.5f;
        if ((item->style & LIB_ITEM_STYLE_NO_FRAME) == 0u) {
            left = left + 3.0f;
            top = top + 3.0f;
            right = right - 3.0f;
            bottom = bottom - 3.0f;
        } else if ((item->style & LIB_ITEM_STYLE_FOCUS_FRAME) != 0u) {
            left = left + LIB_ITEM_FOCUS_INSET;
            top = top + LIB_ITEM_FOCUS_INSET;
            right = right - LIB_ITEM_FOCUS_INSET;
            bottom = bottom - LIB_ITEM_FOCUS_INSET;
        }
    } else {
        /* g_screenHeight is the float right after g_screenWidth. */
        f32 *screen = &g_screenWidth;

        left = 0.0f;
        top = 0.0f;
        right = screen[0];
        bottom = screen[1];
    }

    if (x0 != NULL) {
        *x0 = left;
    }
    if (y0 != NULL) {
        *y0 = top;
    }
    if (x1 != NULL) {
        *x1 = right;
    }
    if (y1 != NULL) {
        *y1 = bottom;
    }
}
