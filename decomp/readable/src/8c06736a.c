#include "game.h"

/* Writes one dirty, shown VMU LCD to its socket. The first socket is port_a when it is ready, else port_b when
 * that one is. The dirty flag is cleared once a write succeeds; a failed write records its result instead. */
static void VmuLcd_UpdateOne(VmuLcd *lcd)
{
    s32 result;

    if ((lcd->flags & VMU_LCD_DIRTY) == 0u) {
        return;
    }
    if ((lcd->flags & VMU_LCD_SHOWN) == 0u) {
        return;
    }
    if ((lcd->flags & VMU_LCD_PORT_A) != 0u) {
        result = pdVmsLcdWrite((u32)lcd->port_a, lcd->pixels, (u32)lcd->rotation);
    } else {
        result = -2;
        if ((lcd->flags & VMU_LCD_PORT_B) != 0u) {
            result = pdVmsLcdWrite((u32)lcd->port_b, lcd->pixels, (u32)lcd->rotation);
        }
    }
    if (result != 0) {
        lcd->result = result;
    } else {
        lcd->flags &= ~VMU_LCD_DIRTY;
    }
}

/* Polls the controller ports, then pushes every changed VMU LCD to its socket. */
void VmuLcd_UpdateAll(void)
{
    s32 index;

    VmuLcd_PollPorts();
    for (index = 0; index < VMU_LCD_COUNT; index++) {
        VmuLcd_UpdateOne(&g_vmuLcds[index]);
    }
}
