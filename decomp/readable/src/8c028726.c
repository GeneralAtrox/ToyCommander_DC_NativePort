#include "game.h"

/* Refreshes every VMU LCD screen by pushing the dirty pixels out to the hardware. */
void Menu_UpdateVmuLcds(void)
{
    VmuLcd_UpdateAll();
}
