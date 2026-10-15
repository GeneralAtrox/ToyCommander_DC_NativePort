#include "game.h"

/* Adds an image at the end of g_overlayImages. Nothing is added if the table is full or the texture fails to load.
 * The image becomes the last element, so Overlay_AddAnim can attach an animation to it. */
void Overlay_AddImage(s32 texture_id, s32 x, s32 y, u32 color, u32 value_38, f32 depth, f32 scale)
{
    s32 index;
    OverlayImage *image;
    SpriteTexture *texture;

    index = g_overlayImageCount;
    if (index >= OVERLAY_IMAGE_MAX) {
        return;
    }
    image = &g_overlayImages[index];

    if (OverlaySprite_Init(&image->sprite, texture_id) == 0) {
        return;
    }

    texture = image->sprite.texture;
    image->width = texture != NULL ? texture->width : 0.0f;
    image->height = texture != NULL ? texture->height : 0.0f;

    image->x = (f32)x;
    image->y = (f32)y;
    image->depth = depth;
    image->scale = scale;
    image->tint = OVERLAY_WHITE;
    image->color = color;
    image->anim = OVERLAY_NO_ANIM;
    image->value_38 = value_38;

    g_overlayLastKind = OVERLAY_KIND_IMAGE;
    g_overlayLastIndex = g_overlayImageCount;
    g_overlayImageCount = g_overlayImageCount + 1;
}
