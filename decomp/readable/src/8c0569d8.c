#include "game.h"

/* Grabs the current screen as RGB pixels, saves them to the file, then frees the pixel buffer.
   Returns the save result, or 0 when the capture could not be allocated. */
s32 Screen_SaveCapture(u32 file, u32 unused_r5, u32 unused_r6, f32 unused_x0, f32 unused_y0, f32 unused_x1, f32 unused_y1)
{
    void *pixels;
    s32 result = 0;

    (void)unused_r5;
    (void)unused_r6;
    /* Stands in for the global slot the original passes to Mem_FreePtr (guest 0x8cffdfe8), which context.md does not name. */
    void *capture_slot = 0;

    pixels = Screen_CaptureRgbAlloc(unused_x0, unused_y0, unused_x1, unused_y1);
    if (pixels == 0) {
        return result;
    }
    result = (s32)Screenshot_Save((const char *)(uintptr_t)file, pixels);
    Mem_FreePtr(&capture_slot);
    return result;
}
