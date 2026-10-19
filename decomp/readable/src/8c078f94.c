#include "game.h"

/* The bits of a float, passed to a variadic callee as a 32-bit word. */
static u32 FloatBits(f32 value)
{
    return *(u32 *)&value;
}

/* Draws the item's texture over its rectangle. The rectangle grows to the texture's size unless the flags keep it,
 * and the texture's UV corners are swapped as the flags say (flip). */
static void DrawItemTexture(LibWinItem *item, f32 *rect, u32 flags)
{
    SpriteTexture *texture = (SpriteTexture *)item->texture;
    SpriteUv uv;
    f32 left;
    f32 span;
    f32 texWidth;
    f32 texHeight;
    f32 tl_u;
    f32 tl_v;
    f32 tr_u;
    f32 tr_v;
    f32 br_u;
    f32 br_v;
    f32 bl_u;
    f32 bl_v;

    if (texture == NULL) {
        return;
    }
    texWidth = texture->width;
    texHeight = texture->height;
    left = rect[0];
    if ((flags & 0x100u) == 0u) {
        if ((rect[2] - left) + 1.0f > texWidth) {
            if ((flags & 0x40u) != 0u) {
                span = rect[2] - left;
                rect[0] = left + 0.5f * span - texWidth * 0.5f;
            }
            rect[2] = rect[0] + texWidth;
        }
        if ((rect[3] - rect[1]) + 1.0f > texHeight) {
            if ((flags & 0x20000000u) != 0u) {
                rect[1] = rect[1] + 0.5f * (rect[3] - rect[1]) - texHeight * 0.5f;
            }
            rect[3] = rect[1] + texHeight;
        }
    }
    if ((flags & 1u) != 0u) {
        rect[0] = rect[0] + 1.0f;
        rect[1] = rect[1] + 1.0f;
        rect[2] = rect[2] + 1.0f;
        rect[3] = rect[3] + 1.0f;
    }

    SpriteUv_Set(texWidth, texHeight, &uv);
    tl_u = uv.u0;
    tl_v = uv.v0;
    tr_u = uv.u1;
    tr_v = uv.v0;
    br_u = uv.u1;
    br_v = uv.v1;
    bl_u = uv.u0;
    bl_v = uv.v1;
    if ((flags & 0x10u) != 0u) {
        Math_SwapF32(&tl_v, &bl_v);
        Math_SwapF32(&tr_v, &br_v);
    }
    if ((flags & 8u) != 0u) {
        Math_SwapF32(&tl_u, &tr_u);
        Math_SwapF32(&br_u, &bl_u);
    }
    Draw_TexturedRectUvNoDepth(texture, rect[0], rect[1], rect[2], rect[3],
                               tl_u, tl_v, tr_u, tr_v, br_u, br_v, bl_u, bl_v);
}

/* Writes the item's text (its data, or a number or float read from its target) into the text buffer and draws it,
 * one line of as many characters as fit the item's width per pass. Returns 0 when not even one character fits;
 * the caller then skips the list box too. */
static int DrawItemText(LibWinItem *item, const f32 *rect, u32 flags)
{
    char *textBuf = g_libWindowTextBuf;
    char number[64];
    char *lineEnd;
    char *digits;
    f32 value;
    f32 textX;
    f32 textY;
    s32 lineChars;
    u32 total;
    u32 len;
    u32 scaled;
    s32 half;
    u32 charOffset = 0u;

    lineChars = sh4_ftrc(((item->rect[2] - item->rect[0]) + -6.0f) / g_defaultFont.glyph_w);
    if (lineChars <= 0) {
        return 0;
    }

    if (item->data != NULL) {
        Shc_StrCpyUnaligned(textBuf, (const char *)item->data, 0u);
    } else {
        textBuf[0] = '\0';
    }

    if (item->type == LIB_ITEM_BAR_SLIDER || item->type == 0x2000u) {
        digits = Text_FormatInt(*(s32 *)item->target);
        strcat(textBuf, digits);
    } else if (item->type == LIB_ITEM_BAR_GAUGE || item->type == 0x4000u) {
        value = *(f32 *)(uintptr_t)item->unknown_30;
        sprintf(number, g_strLibFloatFmt, FloatBits(value));
        strcat(textBuf, number);
    }

    total = (u32)strlen(textBuf);
    len = total;
    lineEnd = textBuf + lineChars;
    if ((s32)len > lineChars && len != 1u) {
        if ((item->style & 0x100u) != 0u) {
            len = len - (u32)lineChars;
            *(u8 *)textBuf = 0xabu;
            memmove(textBuf + 1, textBuf + 1 + len, (u32)lineChars);
        } else {
            *lineEnd = '\0';
        }
        len = (u32)strlen(textBuf);
    }

    /* Horizontal position: centred on the rectangle when the style says so. */
    textX = rect[0];
    if ((item->style & 0x40u) != 0u) {
        scaled = (u32)sh4_ftrc(g_defaultFont.glyph_w) * len;
        half = (s32)scaled / 2;
        textX = (rect[0] + rect[2]) * 0.5f - (f32)half;
    }

    /* Vertical position: centred when the style says so, or when the rectangle is two glyphs high. */
    textY = rect[1];
    if ((item->style & 0x20000000u) != 0u
        || (rect[3] - rect[1]) == g_defaultFont.glyph_h * 2.0f) {
        textY = (rect[1] + rect[3]) * 0.5f - g_defaultFont.glyph_h * 0.5f;
    }
    if ((flags & 0x40000000u) != 0u) {
        textY = textY + 1.0f;
    } else if ((flags & 1u) != 0u) {
        textX = textX + 1.0f;
        textY = textY + 1.0f;
    }

    for (;;) {
        g_textColor = item->color2;
        if ((item->style & 0x80u) != 0u) {
            g_textOutlineColor = 0xff000000u;
        } else {
            g_textOutlineColor = TEXT_NO_OUTLINE;
        }
        Text_Draw(textBuf, textX, textY);
        if ((flags & 0x20000040u) != 0u) {
            return 1;
        }
        charOffset = charOffset + (u32)lineChars;
        textY = textY + g_defaultFont.glyph_h;
        if ((s32)charOffset >= (s32)total) {
            return 1;
        }
        if (!((rect[3] - g_defaultFont.glyph_h) > textY)) {
            return 1;
        }
        strncpy(textBuf, (const char *)item->data + charOffset, (u32)lineChars);
        *lineEnd = '\0';
    }
}

/* Draws the content of a window item: its texture or its text, then the entries of a list box. */
void Lib_WindowDrawItemContent(LibWinItem *item, u32 unused)
{
    f32 rect[4];
    u32 flags = item->style;

    if ((flags & 0x02000000u) != 0u) {
        if (g_blinkOn == 0u) {
            return;
        }
    }
    if (item->id != -1) {
        flags = flags | unused;
    }

    Lib_WindowItemGetRect(item, &rect[0], &rect[1], &rect[2], &rect[3]);
    g_clipMinX = rect[0];
    g_clipMinY = rect[1];
    g_clipMaxX = rect[2];
    g_clipMaxY = rect[3];
    g_clipRectFn(sh4_ftrc(rect[0]), sh4_ftrc(rect[1]), sh4_ftrc(rect[2]), sh4_ftrc(rect[3]));

    if ((flags & 0x00100000u) != 0u) {
        PvrHeader_Submit(&g_pvrHeaders[4]);
        Lib_WindowDrawItemBar(item, rect);
    }

    if ((flags & 0x00040000u) != 0u) {
        DrawItemTexture(item, rect, flags);
    } else if ((flags & 0x00800000u) == 0u) {
        if (DrawItemText(item, rect, flags) == 0) {
            return;
        }
    }

    if (item->type == LIB_ITEM_LISTBOX) {
        Lib_WindowDrawListBox(item, rect);
    }
}
