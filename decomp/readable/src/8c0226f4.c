#include "game.h"

/* Resets the overlay image count and marks the last element as having no kind. */
void Overlay_ClearImages(void)
{
    g_overlayImageCount = 0;
    g_overlayLastKind = OVERLAY_KIND_NONE;
}
