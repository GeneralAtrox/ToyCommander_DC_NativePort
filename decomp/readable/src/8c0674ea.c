#include "game.h"

/* Copies a 48x32 source bitmap into one VMU LCD: a zero source byte lights the pixel, any other clears it.
 * The screen is marked dirty and shown. */
void VmuLcd_SetImage(s32 lcd, const u8 *pixels)
{
    VmuLcd *screen = &g_vmuLcds[lcd];
    s32 i;

    for (i = 0; i < VMU_LCD_PIXELS; i++) {
        if (pixels[i] == 0) {
            screen->pixels[i] = VMU_LCD_PIXEL_ON;
        } else {
            screen->pixels[i] = 0;
        }
    }

    screen->flags |= VMU_LCD_DIRTY | VMU_LCD_SHOWN;
}
