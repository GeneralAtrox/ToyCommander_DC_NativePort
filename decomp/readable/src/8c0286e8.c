#include "game.h"

/* Removes every light from the light list. */
void Menu_ClearLights(void)
{
    (void)Light_SetList(NULL);
}
