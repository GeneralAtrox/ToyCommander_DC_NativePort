#include "game.h"

/* Draws the menu backdrop, then a full-width flat alpha rectangle over it. */
void Menu_DrawBlank(void)
{
    Menu_DrawBackdrop();
    Draw_BeginFlatAlpha();
    Draw_FlatRect(0x7fffffffu, 40.0f, 100.0f, 600.0f, 370.0f, 0.0001f);
}
