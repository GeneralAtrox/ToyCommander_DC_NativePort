#include "game.h"

/* Adds a full-screen background image as the next overlay image. */
void Overlay_AddBackground(s32 texture_id)
{
    s32 count = g_overlayImageCount;
    OverlayImage *image;

    if (count >= OVERLAY_IMAGE_MAX) {
        return;
    }
    image = &g_overlayImages[count];
    if (OverlaySprite_Init(&image->sprite, texture_id) == 0) {
        return;
    }

    image->width = OVERLAY_SCREEN_W;
    image->height = OVERLAY_SCREEN_H;
    image->x = 0.0f;
    image->y = 0.0f;
    image->depth = OVERLAY_BACKGROUND_DEPTH;
    image->scale = 1.0f;
    image->tint = OVERLAY_WHITE;
    image->anim = OVERLAY_NO_ANIM;
    image->color = 0u;
    image->value_38 = 0u;

    /* A background is not an animation target. */
    g_overlayLastKind = OVERLAY_KIND_NONE;
    g_overlayLastIndex = 0;
    g_overlayImageCount = g_overlayImageCount + 1;
}
