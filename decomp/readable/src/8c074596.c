#include "game.h"

/* Smallest power of two that is at least v. */
static u32 pow2_ge(u32 v)
{
    u32 p = 1u;

    while (p < v) {
        p = p << 1;
    }
    return p;
}

/* The BIOS font calls below return a word in r0, which game.h does not declare: call them through a cast. */
static u32 FontBaseAddress(void)
{
    return ((u32(*)(void))Sdk_BiosFontGetAddress)();
}

static u32 FontGlyphOffset(s32 encoding, u32 code)
{
    return ((u32(*)(s32, u32))Sdk_BiosFontGlyphOffset)(encoding, code);
}

static u32 FontStepPending(void)
{
    return ((u32(*)(void))Sdk_BiosFontLock)();
}

/* Makes the glyph's texture, expands its 1-bit BIOS-font bitmap into g_libGlyphPixels (ARGB1555), uploads it and
 * sets the glyph's UV rectangle. Returns 1 on success; on failure the texture is released and glyph->texture is 0. */
u32 Lib_FontRenderGlyph(FontGlyph *glyph, s32 encoding, s32 code)
{
    u8 size[2] = {0, 0};     /* glyph width and height in pixels (filled by Sdk_BiosFontGetGlyphSize) */
    LibImageInfo info;
    u8 bitmap[0x80] = {0};   /* the glyph's bits, copied from the BIOS font */
    SpriteTexture *created = NULL;
    u32 bitCount;
    u32 bitmapBytes;
    u32 fontBase;
    u32 fontOffset;
    u8 *fontCursor;
    u8 bits = 0u;
    u32 bitsLeftInByte = 1u;
    u32 bitsLeft;
    u32 column = 0u;
    u16 *pixel;
    u32 rowSkip;
    s32 pixelCount;
    u32 uploaded;

    Sdk_BiosFontGetGlyphSize(encoding, code, size);

    Mem_Zero(&info, IMAGE_INFO_SIZE);
    info.punchThrough = 1;
    info.redBits = 5;
    info.greenBits = 5;
    info.blueBits = 5;

    created = (SpriteTexture *)Mem_AllocAligned(SPRITE_TEXTURE_SIZE);
    if (created != NULL) {
        Mem_Zero(created, SPRITE_TEXTURE_SIZE);
        if (g_renderMode == RENDER_MODE_PVR) {
            if (Texture_CreateEmpty(created, &info, pow2_ge(size[0]), pow2_ge(size[1]), 1) == 0) {
                Mem_FreeAligned(created);
                created = NULL;
            }
        } else {
            Mem_FreeAligned(created);
            created = NULL;
        }
    }

    glyph->texture = created;
    if (created == NULL) {
        return 0u;
    }

    bitCount = (u32)size[0] * (u32)size[1];
    bitmapBytes = (u32)Shc_DivS32(8, (s32)bitCount);

    fontBase = FontBaseAddress();
    fontOffset = FontGlyphOffset(encoding, (u32)code);
    while (FontStepPending() != 0u) {
    }
    Mem_Copy(bitmap, (const void *)(uintptr_t)(fontBase + fontOffset), bitmapBytes);
    Sdk_BiosFontUnlock();

    /* Pixel rows are the texture's width, so skip the rest of each row (in bytes). */
    rowSkip = ((u32)sh4_ftrc(created->width) - (u32)size[0]) << 1;
    pixelCount = sh4_ftrc(created->width * created->height);
    Mem_Zero(g_libGlyphPixels, (u32)pixelCount << 1);

    pixel = g_libGlyphPixels;
    fontCursor = bitmap;
    for (bitsLeft = bitCount; (s32)bitsLeft > 0; bitsLeft = bitsLeft - 1u) {
        bitsLeftInByte = bitsLeftInByte - 1u;
        if (bitsLeftInByte == 0u) {
            bitsLeftInByte = 8u;
            bits = *fontCursor;
            fontCursor = fontCursor + 1;
        }
        if ((bits & 0x80u) != 0u) {
            *pixel = LIB_GLYPH_PIXEL_SET;
        } else {
            *pixel = 0u;
        }
        pixel = pixel + 1;
        column = column + 1u;
        if ((s32)column >= (s32)size[0]) {
            column = 0u;
            pixel = (u16 *)((u8 *)pixel + rowSkip);
        }
        bits = (u8)(bits << 1);
    }

    uploaded = 0u;
    if (g_renderMode == RENDER_MODE_PVR) {
        uploaded = (u32)Texture_Upload(created, g_libGlyphPixels);
    }

    if (uploaded != 0u) {
        glyph->code = code;
        glyph->uv.u0 = 0.0f;
        glyph->uv.v0 = 0.0f;
        glyph->uv.u1 = (f32)size[0] / created->width;
        glyph->uv.v1 = (f32)size[1] / created->height;
        glyph->offset_x = 0.0f;
        glyph->offset_y = 0.0f;
        return 1u;
    }

    if (g_renderMode == RENDER_MODE_PVR) {
        Texture_FreeSurface(created);
    }
    Mem_FreeAligned(created);
    glyph->texture = NULL;
    return 0u;
}
