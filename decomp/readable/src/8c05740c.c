#include "game.h"

/* Fills info with the screen's image format: the bits per colour channel for the frame buffer format, and the
 * screen size. Returns 0 when there is no info or no display buffer yet. */
s32 Texture_GetScreenImageInfo(LibImageInfo *info)
{
    u32 format;

    if (!info) {
        return 0;
    }
    if (g_displayReady == 0) {
        return 0;
    }
    Mem_Zero(info, IMAGE_INFO_SIZE);
    format = g_frameBufferFormat;
    if (format == FB_FORMAT_RGB555 || format == FB_FORMAT_ARGB1555) {
        if (format == FB_FORMAT_ARGB1555) {
            info->punchThrough = 5;
        }
        IMAGE_RED_BITS(info) = 5;
        IMAGE_GREEN_BITS(info) = 5;
        IMAGE_BLUE_BITS(info) = 5;
    } else if (format == FB_FORMAT_RGB888 || format == FB_FORMAT_ARGB8888) {
        if (format == FB_FORMAT_ARGB8888) {
            info->punchThrough = 8;
        }
        IMAGE_RED_BITS(info) = 8;
        IMAGE_GREEN_BITS(info) = 8;
        IMAGE_BLUE_BITS(info) = 8;
    } else {
        IMAGE_RED_BITS(info) = 5;
        IMAGE_GREEN_BITS(info) = 6;
        IMAGE_BLUE_BITS(info) = 5;
    }
    info->width = sh4_ftrc(g_screenWidth);
    info->height = sh4_ftrc(g_frameBufferHeight);
    return 1;
}
