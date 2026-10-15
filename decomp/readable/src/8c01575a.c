#include "game.h"

/* Draws tex with its centre at (x, y). Returns 0 and draws nothing when tex is null. */
s32 Sprite_DrawCentered(PvrPolyHeader *h, SpriteTexture *tex, f32 x, f32 y, f32 depth)
{
    f32 width;
    f32 height;
    f32 halfWidth;
    f32 halfHeight;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;

    if (!tex) {
        return 0;
    }

    width = Texture_GetWidth(tex);
    height = Texture_GetHeight(tex);
    halfWidth = width * 0.5f;
    halfHeight = height * 0.5f;

    x0 = x - halfWidth;
    x1 = x0 + width;
    y0 = y - halfHeight;
    /* The bottom edge is offset by the width, not the height. Kept as the original does. */
    y1 = y0 + width;

    Sprite_DrawRect(h, tex, x0, y0, x1, y1, depth);
    return 1;
}
