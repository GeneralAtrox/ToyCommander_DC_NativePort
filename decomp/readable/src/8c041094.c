#include "game.h"

/* Resolves the texture of each glyph of a font whose glyphs follow its 0x28-byte header. A glyph's texture starts
 * as a texture id (<= 0: none) and becomes the SpriteTexture; its UV rectangle is then moved by the texture's
 * reciprocal size. The font is finally selected with a scale of 1, a gap of 2 and a space width of 8. */
void SpriteSet_Resolve(void *set)
{
    TextFont *font = (TextFont *)set;
    s32 count;
    s32 i;

    font->glyphs = (FontGlyph *)((u8 *)font + 0x28);
    count = (s32)font->glyph_count;
    for (i = 0; i < count; i++) {
        FontGlyph *glyph = &font->glyphs[i];
        u32 texture_id = (u32)(uintptr_t)glyph->texture;
        SpriteTexture *texture;
        SpriteUv uv = {0};

        if ((s32)texture_id > 0) {
            sh4_set_r(14, sh4_r(14));
            texture = Texture_Get(texture_id);
            glyph->texture = texture;
            if (texture != NULL) {
                SpriteUv_FromTexture(&uv, texture);
                glyph->uv.u0 = glyph->uv.u0 + uv.inv_width;
                glyph->uv.u1 = glyph->uv.u1 + uv.inv_width;
                glyph->uv.v0 = glyph->uv.v0 + uv.inv_height;
                glyph->uv.v1 = glyph->uv.v1 + uv.inv_height;
            }
        }
    }

    Font_Select(font, 1.0f, 2.0f, 8.0f);
}
