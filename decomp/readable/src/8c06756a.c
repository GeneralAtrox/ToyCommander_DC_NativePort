#include "game.h"

/* Returns the pixel buffer of the LCD at index lcd. */
u8 *VmuLcd_GetPixels(s32 lcd)
{
    return g_vmuLcds[lcd].pixels;
}
