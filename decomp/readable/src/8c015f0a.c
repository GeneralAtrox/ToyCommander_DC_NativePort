#include "game.h"

/* Sets up the six HUD poly headers. Each one is initialised as a sprite header, with
 * flip flags for the aim-flipped and sprite headers. */
void Hud_InitHeaders(void)
{
    PvrHeader_InitSprite(&g_hudHeaderAim, 0, 0, 0);
    PvrHeader_InitSprite(&g_hudHeaderAimFlipped, 1, 1, 0);
    PvrHeader_InitSprite(&g_spriteHeader, 1, 1, 0);
    PvrHeader_InitSprite(&g_hudHeader, 0, 0, 0);
    PvrHeader_InitSprite(&g_hudHeaderRight, 0, 0, 0);
    PvrHeader_InitSprite(&g_hudHeaderTinted, 0, 0, 1);
}
