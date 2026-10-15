#include "game.h"

/* Chooses the frame buffer height from the display flags (496 lines when no size flag is set), stores it with the
 * Kamui line mode for the callback, and sets the Y scale from the configured height. */
void Display_SelectLines(KmLinesArg *arg)
{
    u32 flags = g_displayConfig->flags;
    f32 height;
    s32 line_mode;

    if ((flags & DISPLAY_CFG_LINES_560) != 0) {
        height = 560.0f;
        line_mode = 4;
    } else if ((flags & DISPLAY_CFG_LINES_544) != 0) {
        height = 544.0f;
        line_mode = 3;
    } else if ((flags & DISPLAY_CFG_LINES_528) != 0) {
        height = 528.0f;
        line_mode = 2;
    } else if ((flags & DISPLAY_CFG_LINES_512) != 0) {
        height = 512.0f;
        line_mode = 1;
    } else {
        height = 496.0f;
        line_mode = 0;
    }

    g_frameBufferHeight = height;
    arg->line_mode = line_mode;
    g_frameBufferYScale = g_frameBufferHeight / (f32)g_displayConfig->height;
}
