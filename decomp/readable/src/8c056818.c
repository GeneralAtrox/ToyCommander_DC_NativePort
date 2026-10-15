#include "game.h"

/* Writes a screenshot's pixel buffer to a file; does nothing without pixels. */
u32 Screenshot_Save(const char *path, const void *pixels)
{
    if (pixels == 0) {
        return 0;
    }
    return File_Save(path, pixels, SCREENSHOT_BYTES);
}
