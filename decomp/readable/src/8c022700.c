#include "game.h"

/* Clears the overlay button state and marks no menu choice as picked. */
void Overlay_ResetButtons(void)
{
    g_overlayButtonCount = 0;
    g_overlaySelectedButton = 0;
    g_menuChoice = MENU_CHOICE_NONE;
    g_overlayLastKind = OVERLAY_KIND_NONE;
}
