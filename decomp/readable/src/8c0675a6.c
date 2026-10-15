#include "game.h"

/* Copies the pixels of LCD src over LCD dst, then marks dst dirty and shown. */
void VmuLcd_Copy(s32 dst, s32 src)
{
    VmuLcd *dstLcd = &g_vmuLcds[dst];
    VmuLcd *srcLcd = &g_vmuLcds[src];

    Mem_Copy(dstLcd->pixels, srcLcd->pixels, VMU_LCD_PIXELS);
    dstLcd->flags |= VMU_LCD_DIRTY | VMU_LCD_SHOWN;
}
