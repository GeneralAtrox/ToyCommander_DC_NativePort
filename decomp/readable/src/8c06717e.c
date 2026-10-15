#include "game.h"

/* Returns the rotation for the VMU LCD on this port: 3 when the VMS reports the
   LCD is turned to the rotated direction, 0 otherwise. */
s32 VmuLcd_GetRotation(s32 port)
{
    s32 direction;

    direction = pdVmsLcdGetDirection((u32)port);
    if (direction == 1) {
        return VMU_LCD_ROTATED;
    }
    return 0;
}
