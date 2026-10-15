#include "game.h"

/* Adds a full-screen image at the given depth. The image is the last one added, so its size is
 * set to the screen size, and the last element is marked as having no animation. */
void Overlay_AddScreenImage(s32 texture_id, f32 depth)
{
    OverlayImage *image;

    if (texture_id < 1) {
        return;
    }

    Overlay_AddImage(texture_id, 0, 0, 0, 0, depth, 1.0f);

    image = &g_overlayImages[g_overlayImageCount - 1];
    image->width = OVERLAY_SCREEN_W;
    image->height = OVERLAY_SCREEN_H;
    g_overlayLastKind = OVERLAY_KIND_NONE;
}
