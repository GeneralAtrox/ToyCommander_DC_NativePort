#include "game.h"

/* Returns the selected overlay button index plus one, or 0 when the overlay has no buttons. */
s32 Overlay_GetSelectedButton(void)
{
    s32 buttonCount = g_overlayButtonCount;

    if (buttonCount <= 0) {
        return 0;
    }
    return (s32)((u32)g_overlaySelectedButton + 1u);
}
