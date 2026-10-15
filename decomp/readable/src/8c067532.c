#include "game.h"

/* Blanks one VMU LCD's pixels and marks it dirty; show == 0 also hides the image. */
void VmuLcd_Clear(s32 lcd, s32 show)
{
    VmuLcd *vmu;

    vmu = &g_vmuLcds[lcd];
    Mem_Zero(vmu->pixels, VMU_LCD_PIXELS);
    vmu->flags |= VMU_LCD_DIRTY | VMU_LCD_SHOWN;
    if (show == 0) {
        vmu->flags &= ~VMU_LCD_SHOWN;
    }
}
