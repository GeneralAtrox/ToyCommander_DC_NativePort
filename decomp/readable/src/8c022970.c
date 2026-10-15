#include "game.h"

/* Adds a full-screen image and sets its tint from the colour values, then clears the last-element kind. */
void Overlay_AddTintedScreenImage(s32 texture_id, f32 depth, f32 r, f32 g, f32 b)
{
    ColorRgbF color;
    OverlayImage *image;
    u32 packed;

    Overlay_AddScreenImage(texture_id, depth);

    image = &g_overlayImages[g_overlayImageCount - 1];

    color.r = r;
    color.g = g;
    color.b = b;
    packed = Color_PackRgb(&color);
    image->tint = packed | 0xff000000u;

    g_overlayLastKind = OVERLAY_KIND_NONE;
}
