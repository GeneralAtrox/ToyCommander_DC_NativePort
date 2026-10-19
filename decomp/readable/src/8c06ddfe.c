#include "game.h"

/* Copies a video object's display rectangle into the four outputs.
 * Returns 0, LIB_VIDEO_ERR_NULL for a NULL object or LIB_VIDEO_ERR_INVALID when it is not valid. */
s32 Lib_VideoGetRect(LibVideo *video, s32 *x, s32 *y, s32 *width, s32 *height)
{
    if (video == NULL) {
        return LIB_VIDEO_ERR_NULL;
    }
    if ((video->flags & LIB_VIDEO_VALID) == 0) {
        return LIB_VIDEO_ERR_INVALID;
    }

    *x = video->x;
    *y = video->y;
    *width = video->width;
    *height = video->height;
    return 0;
}
