#include "game.h"

/* Marks one VMU LCD as changed and shown so the next UpdateAll pushes its pixels. */
void VmuLcd_Refresh(s32 lcd)
{
    VmuLcd *vmu = &g_vmuLcds[lcd];

    vmu->flags |= VMU_LCD_DIRTY | VMU_LCD_SHOWN;
}
