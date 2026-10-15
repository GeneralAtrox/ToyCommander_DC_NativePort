#include "game.h"

/* Refreshes the ready flags and rotation of one LCD from its two sockets. */
static void VmuLcd_PollSockets(VmuLcd *lcd)
{
    s32 isReady;

    isReady = pdVmsLcdIsReady((u32)lcd->port_a);
    if (isReady != 0) {
        if ((lcd->flags & VMU_LCD_PORT_A) == 0u) {
            lcd->flags = (lcd->flags & ~(VMU_LCD_PORT_A | VMU_LCD_PORT_B))
                | VMU_LCD_DIRTY | VMU_LCD_PORT_A;
            lcd->rotation = VmuLcd_GetRotation(lcd->port_a);
        }
        return;
    }

    isReady = pdVmsLcdIsReady((u32)lcd->port_b);
    if (isReady == 0) {
        lcd->flags &= ~(VMU_LCD_PORT_A | VMU_LCD_PORT_B);
    }
    else if ((lcd->flags & VMU_LCD_PORT_B) == 0u) {
        lcd->flags = (lcd->flags & ~(VMU_LCD_PORT_A | VMU_LCD_PORT_B))
            | VMU_LCD_DIRTY | VMU_LCD_PORT_B;
        lcd->rotation = VmuLcd_GetRotation(lcd->port_b);
    }
}

/* Polls the first four LCDs in order; each one follows the state of its ports. */
void VmuLcd_PollPorts(void)
{
    s32 index;

    for (index = 0; index < 4; index++) {
        VmuLcd_PollSockets(&g_vmuLcds[index]);
    }
}
