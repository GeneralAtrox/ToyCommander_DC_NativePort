#include "game.h"

// Selects a 1-based button number: stores it as a 0-based index in both the
// selected button and the cursor. Ignored when there are no buttons or the number is not positive.
void Overlay_SelectButton(s32 number)
{
    s32 index;

    if (g_overlayButtonCount <= 0) {
        return;
    }
    if (number <= 0) {
        return;
    }
    index = number - 1;
    g_overlaySelectedButton = index;
    g_overlayButtonCursor = index;
}
