#include "game.h"

/* Sets up a font's glyph grid over its texture. Returns 0 if the texture could not be loaded or the grid
 * runs past the texture's edge. */
s32 Font_Load(const char *texture_name, FontSheet *font, f32 glyph_w, f32 glyph_h)
{
    SpriteTexture *texture;
    PvrPolyHeader *header;
    SpriteUv uv = { 0 };
    f32 cell_u;
    f32 cell_v;
    f32 u;
    f32 v;
    f32 u_limit;
    s32 glyph_count;
    s32 i;

    if (font == NULL) {
        font = &g_defaultFont;
    }
    header = &font->header;

    font->glyph_w = glyph_w;
    font->glyph_h = glyph_h;

    texture = Texture_Load(texture_name, 1);
    font->texture = texture;
    if (texture == NULL) {
        return 0;
    }

    if (texture->has_alpha != 0) {
        PvrHeader_InitTexturedAlphaNoDepth(header, texture);
        header->tsp &= ~PVR_TSP_USE_ALPHA;
    } else {
        PvrHeader_InitTexturedNoDepth(header, texture);
    }
    header->tsp &= ~PVR_TSP_FILTER_MASK;

    SpriteUv_Set(texture->width, texture->height, &uv);

    cell_u = glyph_w * uv.inv_width;
    cell_v = glyph_h * uv.inv_height;
    font->cell_u = cell_u;
    font->cell_v = cell_v;

    u = uv.u0;
    v = uv.v0;
    u_limit = 1.0f + uv.inv_width;
    glyph_count = (s32)(sizeof(font->glyph_uv) / sizeof(font->glyph_uv[0]));

    for (i = 0; i < glyph_count; i++) {
        font->glyph_uv[i].x = u;
        font->glyph_uv[i].y = v;

        u = u + cell_u;
        if (u + cell_u > u_limit) {
            /* Start the next row. */
            u = uv.u0;
            v = v + cell_v;

            /* The last glyph has no next row to check. */
            if (i < glyph_count - 1 && v + cell_v > uv.v1) {
                return 0;
            }
        }
    }

    return 1;
}
