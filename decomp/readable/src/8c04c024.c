#include "game.h"

/* Waits for the vertical blank, then applies the new display position. */
void Display_SetPositionVSync(s32 x, s32 y)
{
    Km_WaitVSync();
    Km_AdjustDisplayPosition(x, y);
}
