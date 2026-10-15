#include "game.h"

/* Waits for a choice from the overlay's button list, using the shared button count and cursor. */
s32 Menu_WaitOverlayChoice(void)
{
    return Menu_WaitChoice(1, g_overlayButtonCount, &g_overlayButtonCursor);
}
