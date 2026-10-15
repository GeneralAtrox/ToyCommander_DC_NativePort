#include "game.h"

/* Allocates a 640x480 RGB buffer and fills it with the current screen contents. */
void *Screen_CaptureRgbAlloc(f32 unused_x0, f32 unused_y0, f32 unused_x1, f32 unused_y1)
{
    void *buffer;

    (void)unused_x0;
    (void)unused_y0;
    (void)unused_x1;
    (void)unused_y1;
    buffer = Mem_AllocAligned(SCREEN_CAPTURE_BYTES);
    Screen_CaptureRgb(buffer);
    return buffer;
}
