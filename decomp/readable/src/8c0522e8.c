#include "game.h"

/* Builds the builtin font's glyph array from the sprite list in the font's source records, then selects the font.
 * A NULL font means the builtin g_defaultTextFont. Returns 1 when the glyph array was built, 0 otherwise. */
u32 Font_LoadBuiltin(TextFont *font)
{
    LibSpriteList list = {0, NULL};
    const u8 *records;
    FontGlyph *glyphs;
    s32 count;
    s32 index;
    u32 glyph_bytes;
    u32 loaded = 0;

    if (Lib_SpriteListLoad(&list, NULL) == 0) {
        return 0;
    }

    if (font == NULL) {
        font = &g_defaultTextFont;
    }

    count = list.count;
    font->glyph_count = (u32)count;
    font->encoding = FONT_ENCODING_NONE;
    glyph_bytes = (u32)count * (u32)sizeof(FontGlyph);
    font->glyphs = (FontGlyph *)Mem_AllocAligned(glyph_bytes);
    glyphs = font->glyphs;

    if (glyphs != NULL) {
        font->color = 0xffffffffu;
        records = (const u8 *)list.records;
        for (index = 0; index < count; index++) {
            const FontGlyph *source = (const FontGlyph *)(records + index * FONT_GLYPH_SOURCE_SIZE);

            glyphs[index].texture = source->texture;
            glyphs[index].uv = source->uv;
            glyphs[index].offset_x = source->offset_x;
            glyphs[index].offset_y = source->offset_y;
        }

        Font_Select(font, 1.0f, FONT_BUILTIN_GAP, FONT_BUILTIN_SPACE_WIDTH);
        loaded = 1;
    }

    Mem_FreeAligned(list.records);
    return loaded;
}
