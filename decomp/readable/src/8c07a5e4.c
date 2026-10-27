#include "game.h"

/* Sizes the window from its cell grid, then places it. x and y give the left/top edge (the right/bottom edge with
 * LIB_WINDOW_STYLE_RIGHT / LIB_WINDOW_STYLE_BOTTOM). LIB_WINDOW_POS_CENTER centres the window on that axis. */
void Lib_WindowPlace(LibWindow *window, f32 x, f32 y)
{
    f32 half = 0.5f;
    f32 posX = x;
    f32 posY = y;
    f32 screenHeight = *(f32 *)((u8 *)&g_screenWidth + 4);
    u32 style;

    window->width = sh4_fmac((f32)LIB_WINDOW_CELL_SCALE, (f32)window->cols * g_defaultFont.glyph_w, 6.0f);
    window->height = sh4_fmac((f32)LIB_WINDOW_CELL_SCALE, (f32)window->rows * g_defaultFont.glyph_h, 6.0f);

    if (posX == LIB_WINDOW_POS_CENTER) {
        posX = g_screenWidth * half - window->width * half;
    }
    if (posY == LIB_WINDOW_POS_CENTER) {
        posY = screenHeight * half - window->height * half;
    }

    style = window->style;
    if ((style & LIB_WINDOW_STYLE_RIGHT) == 0) {
        window->rect[0] = floorf(posX + half);
        window->rect[2] = posX + window->width - 1.0f;
    } else {
        window->rect[2] = floorf(posX + half);
        window->rect[0] = posX - window->width + 1.0f;
    }

    if ((style & LIB_WINDOW_STYLE_BOTTOM) == 0) {
        window->rect[1] = floorf(posY + half);
        window->rect[3] = posY + window->height - 1.0f;
    } else {
        window->rect[3] = floorf(posY + half);
        window->rect[1] = posY - window->height + 1.0f;
    }
}
