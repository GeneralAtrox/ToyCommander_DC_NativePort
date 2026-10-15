/* S48: engine library system (project.json extra_functions); designed by its designer.
 * BIOS-font glyph cache of a LibFont (Lib_FontGlyph*), LibSprite drawing, and two strays (Lib_ModVolEmitPoly,
 * Lib_DisplaySetFlagIfState2). Glyphs come from the BIOS ROM font as 1 bit per pixel and are expanded into
 * g_libGlyphPixels (ARGB1555) before they are loaded as a texture. */
#ifndef S48_H
#define S48_H

#define LIB_FONT_MAX_GLYPHS 255       /* Lib_FontGlyphGet fails when glyph_count reaches it */
#define LIB_FONT_ENCODING_PLAIN 6     /* Lib_FontRenderGlyph; other encodings use Lib_FontRenderGlyphBold */
#define LIB_GLYPH_PIXEL_COUNT 0x400   /* g_libGlyphPixels (room up to the next global) */
#define LIB_GLYPH_PIXEL_SET 0xffff    /* ARGB1555 white */
#define LIB_SJIS_LEAD_MIN 0x80        /* Lib_SjisNextChar: lead bytes 0x80..0x9f start a two-byte code */
#define LIB_SJIS_LEAD_MAX 0x9f

#endif
