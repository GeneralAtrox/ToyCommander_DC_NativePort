#include "game.h"

/* Returns the flags word (VMU_LCD_* bits) of one VMU LCD. */
u32 VmuLcd_GetFlags(s32 lcd)
{
    return g_vmuLcds[lcd].flags;
}
