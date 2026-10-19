#include "game.h"

/* One colour channel as a byte: 0 at or below ~0.5/255, 255 near 1, else value * 256.
 * Written as !(a > b) so that NaN gives 0. */
static u32 Overlay_ColorByte(f32 value)
{
    if (!(value > 0.0019599998f)) {
        return 0u;
    }
    if (!(0.99803996f > value)) {
        return 255u;
    }
    return (u32)sh4_ftrc(OVERLAY_COLOR_SCALE * value);
}

/* Appends a solid rectangle to the overlay. Colour and alpha are 0..1; nothing is added when the list is full. */
void Overlay_AddRect(s32 x, s32 y, s32 width, s32 height, f32 depth, f32 r, f32 g, f32 b, f32 a)
{
    s32 count;
    OverlayRect *rect;
    u32 alpha;
    u32 red;
    u32 green;
    u32 blue;

    count = g_overlayRectCount;
    if (count >= OVERLAY_RECT_MAX) {
        return;
    }

    rect = &g_overlayRects[count];
    rect->x = (f32)x;
    rect->y = (f32)y;
    rect->width = (f32)width;
    rect->height = (f32)height;
    rect->depth = depth;

    alpha = Overlay_ColorByte(a);
    red = Overlay_ColorByte(r);
    green = Overlay_ColorByte(g);
    blue = Overlay_ColorByte(b);
    rect->argb = (alpha << 24) | (red << 16) | (green << 8) | blue;
    rect->translucent = (0.99899995f > a) ? 1u : 0u;

    /* The new rectangle is not an animatable element, so no index is named. */
    g_overlayLastKind = OVERLAY_KIND_NONE;
    g_overlayLastIndex = -1;
    g_overlayRectCount = count + 1;
}
