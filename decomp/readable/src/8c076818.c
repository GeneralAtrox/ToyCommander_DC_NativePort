#include "game.h"

/* Draws the focus frame of a window: the focused item's rectangle is drawn one step in front of the sprites,
 * and the clip rectangle is set to the whole screen. */
void Lib_WindowDrawFocus(LibWindow *window)
{
    LibWinItem *item;
    f32 *screen_size;
    f32 depth_offset;
    f32 clip_max_x;
    f32 clip_max_y;

    if (window->focus_id < 0) {
        return;
    }
    item = Lib_WindowFindItem(window, window->focus_id);
    if (item == 0) {
        return;
    }

    depth_offset = 0.5f * g_libWindowDepthStep;
    g_spriteDepthNoAlpha = depth_offset + g_spriteDepthNoAlpha;
    PvrHeader_Submit(&g_pvrHeaders[4]);

    /* g_screenWidth is followed by g_screenHeight. */
    screen_size = &g_screenWidth;
    clip_max_x = screen_size[0] - 1.0f;
    clip_max_y = screen_size[1] - 1.0f;
    g_clipMinX = 0.0f;
    g_clipMinY = 0.0f;
    g_clipMaxX = clip_max_x;
    g_clipMaxY = clip_max_y;
    ((void (*)(s32, s32, s32, s32, f32, f32, f32, f32))g_clipRectFn)(
        sh4_ftrc(g_clipMinX), sh4_ftrc(g_clipMinY), sh4_ftrc(clip_max_x), sh4_ftrc(clip_max_y),
        0.0f, clip_max_x, clip_max_y, 0.0f);

    Lib_DrawRectFrame(0xff000000u, item->rect[0], item->rect[1], item->rect[2], item->rect[3], 0.9999999f);

    depth_offset = g_libWindowDepthStep * 0.5f;
    g_spriteDepthNoAlpha = g_spriteDepthNoAlpha - depth_offset;
}
