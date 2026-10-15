#include "game.h"

/* Sets a glyph's pixel size from its UV rectangle, its texture's size and the scale.
 * A glyph without a texture gets zero size. */
void Glyph_ComputeSize(FontGlyph *glyph, f32 scale)
{
    SpriteTexture *texture = glyph->texture;
    f32 pixel_width;
    f32 pixel_height;

    if (texture == NULL) {
        glyph->width = 0.0f;
        glyph->height = 0.0f;
        return;
    }

    pixel_width = (glyph->uv.u1 - glyph->uv.u0) * texture->width * scale;
    pixel_height = (glyph->uv.v1 - glyph->uv.v0) * scale * texture->height;

    glyph->width = floorf(pixel_width + 0.5f);
    glyph->height = floorf(pixel_height + 0.5f);
}
