/* S30: text fonts (TextFont, s20.h) and their glyphs, drawing text with the active font (upright or rotated),
 * and the script text box: word layout into g_textWords, auto-fit, justified lines, scrolling.
 * The debug bitmap font (FontSheet, Text_Draw, Text_GetWidth) is S16's, not this. */
#ifndef S30_H
#define S30_H

/* ---- Fonts ----
 * A NULL font means g_defaultTextFont (the builtin font) in Font_SetScale, Font_Select and the load / free
 * functions, but the active font (g_activeFont, s20.h) in Font_GetGlyph, Font_GetGlyphSize and
 * Font_ReleaseGlyph. Font_Select makes a font the active one; the Font_*Text and Font_DrawGlyph* functions draw
 * with the active font. A font with encoding FONT_ENCODING_NONE (s20.h) has its own glyph array; any other
 * encoding is an SDK LibFont, and the glyph functions go to Lib_FontGlyphGet / Lib_FontGlyphRelease /
 * Lib_FontNextChar instead. */

/* One glyph: a rectangle of a texture. */
typedef struct FontGlyph {
    struct SpriteTexture *texture; /* 0x00: NULL = nothing drawn */
    UvRect uv;               /* 0x04: u0, v0 top left; u1, v1 bottom right */
    f32 offset_x;            /* 0x14: subtracted from the pen x */
    f32 offset_y;            /* 0x18: subtracted from the pen y */
    f32 width;               /* 0x1c: pixels, floor((u1 - u0) * texture width * scale + 0.5) (Glyph_ComputeSize) */
    f32 height;              /* 0x20: pixels, the same from v and the texture height */
    s32 code;                /* 0x24: character code of a cached SDK glyph (Lib_FontGlyphGet searches by it) */
} FontGlyph; /* 0x28 bytes: TextFont.glyphs stride */

/* Font_LoadBuiltin copies FONT_GLYPH_SOURCE_SIZE bytes of each source record (texture, uv, offsets). It gets the
 * records from Lib_SpriteListLoad(&list, path), and its own r5 reaches that call unchanged as path (no caller
 * of Font_LoadBuiltin is known, so its prototype keeps one parameter). */
#define FONT_GLYPH_SOURCE_SIZE 0x1c

/* Old names of the whole font record: TextFont (s20.h) now declares every field. Kept so that older readable
 * files build; new code uses TextFont. */
typedef TextFont TextFontEx;
#define FONT_EX(f) ((TextFont *)(f))

/* Font_LoadBuiltin's Font_Select(font, 1.0f, FONT_BUILTIN_GAP, FONT_BUILTIN_SPACE_WIDTH). */
#define FONT_BUILTIN_GAP 2.0f
#define FONT_BUILTIN_SPACE_WIDTH 8.0f

/* The font's first code that is drawn: codes up to this one only advance the pen by space_scaled. */
#define FONT_SPACE_CODE 0x20

/* Glyph drawing submits g_pvrHeaders[FONT_GLYPH_HEADER] (s18) with this texture filter (PVR_TSP_FILTER_MASK
 * bits of tsp) while the glyph texture changes, then sets the filter back to point sampling. */
#define FONT_GLYPH_HEADER 14     /* PVR_HEADER_TEXTURED | PVR_HEADER_NO_DEPTH | PVR_HEADER_ALPHA (s15.h) */
#define FONT_TSP_BILINEAR 0x00002000u

/* ---- Rotated text ----
 * Angles are 0x10000 per turn. The align flags of Font_DrawTextRotated / Font_GetTextQuad move the text
 * relative to (x, y) before rotating it. */
#define TEXT_ALIGN_CENTER_X 0x1u
#define TEXT_ALIGN_CENTER_Y 0x2u
#define TEXT_ALIGN_RIGHT 0x4u
#define TEXT_ALIGN_BOTTOM 0x8u

/* The four screen corners of a rotated string (Font_GetTextQuad). */
typedef struct TextQuad {
    Vec2 corners[4];         /* 0x00 */
} TextQuad; /* 0x20 bytes */

/* ---- Text box ----
 * TextBox_Layout copies the text (up to TEXT_BUFFER_MAX chars) into g_textBuffer, cuts it into words (runs
 * of chars > ' ', at most TEXT_WORD_MAX chars, NUL-terminated in place) and places them in g_textWords,
 * line by line inside the box; when the text does not fit it shrinks the scale and starts again. A word that
 * is a marker char changes the colour or the line. TextBox_Draw draws each word, then its shadow. The scroll
 * version lays out into the same arrays and draws the words inside g_textScrollClip, moved by the scroll. */
#define TEXT_BUFFER_MAX 0xc17    /* chars copied into g_textBuffer (plus the NUL) */
#define TEXT_WORD_MAX 0x3f       /* chars of one word (a local buffer) */
#define TEXT_WORDS_MAX 400       /* g_textWords: the space up to g_textScrollClip */

#define TEXT_MARK_PARAGRAPH 0xa7 /* new paragraph, default colour */
#define TEXT_MARK_WHITE 0xb5     /* new paragraph, white */
#define TEXT_MARK_HIGHLIGHT 0x40 /* '@': new paragraph, highlight colour */
#define TEXT_MARK_BREAK 0xa4     /* line break; the following lines are not justified */

#define TEXTBOX_COLOR_DEFAULT 0xffffe700u
#define TEXTBOX_COLOR_WHITE 0xffffffffu
#define TEXTBOX_COLOR_HIGHLIGHT 0xffffc833u
#define TEXTBOX_COLOR_SHADOW 0xff11429eu

/* One laid-out word. */
typedef struct TextWord {
    f32 x;                   /* 0x00: screen position of the word */
    f32 y;                   /* 0x04 */
    const char *text;        /* 0x08: in g_textBuffer */
    f32 width;               /* 0x0c: Font_GetTextWidth at the layout scale */
    u32 color;               /* 0x10: ARGB, TEXTBOX_COLOR_* */
} TextWord; /* 0x14 bytes */

/* g_textScrollClip: the visible rectangle of the scroll text. */
typedef struct TextRect {
    f32 x0, y0;              /* 0x00: top left */
    f32 x1, y1;              /* 0x08: bottom right */
} TextRect; /* 0x10 bytes */

#endif
