#include "game.h"

/* Smallest power of two that is >= n. */
static u32 pow2ge(u32 n)
{
    u32 r = 1u;
    while (r < n) {
        r = r << 1;
    }
    return r;
}

/* Texture size in pixels, or 0 when there is no texture. */
static f32 texture_width(const SpriteTexture *tex)
{
    if (tex == NULL) {
        return 0.0f;
    }
    return tex->width;
}

static f32 texture_height(const SpriteTexture *tex)
{
    if (tex == NULL) {
        return 0.0f;
    }
    return tex->height;
}

/* Writes the texel at dot. A set cell also fills the three texels left of and above it (a 2x2 block). */
static void plot_cell(u16 *dot, u16 mask, u16 stride)
{
    *dot = mask;
    if (mask != 0u) {
        dot[-1] = mask;
        dot[-stride] = mask;
        dot[-stride - 1] = mask;
    }
}

/* game.h declares these void, but the original uses the value they leave in r0. */
static u32 call_fn_8c0c1078(void)
{
    return ((u32 (*)(void))Sdk_BiosFontGetAddress)();
}

static u32 call_fn_8c0c10bc(s32 param_r4, u32 param_r5)
{
    return ((u32 (*)(s32, u32))Sdk_BiosFontGlyphOffset)(param_r4, param_r5);
}

static u32 call_fn_8c0c108c(void)
{
    return ((u32 (*)(void))Sdk_BiosFontLock)();
}

/* Builds a texture from a 1-bit-per-cell map (cols x rows, packed MSB first, row-major) in PVR mode, uploads it
 * and stores the texture in the slot at param_r4 with its UV offset and scale. Returns 1 on success. On failure
 * the texture is freed and the slot is cleared.
 *
 * Slot layout: +0 texture, +4/+8 UV offset (zero), +12/+16 UV scale, +20/+24 second offset (zero), +36 param_r6. */
u32 Lib_FontRenderGlyphBold(FontGlyph *glyph, s32 encoding, s32 code)
{
    u32 param_r4 = (u32)(uintptr_t)glyph;
    u32 param_r5 = encoding;
    u32 param_r6 = code;
    u8 *image = (u8 *)(uintptr_t)param_r4;
    u16 *texels = (u16 *)((u8 *)&g_displayModeIndex + 0xf8);
    /* The packed cell bits are copied to the start of cellBytes. The map dimensions sit at offset 128, so a
     * large copy overwrites them; the code reads them again after the copy, as the original does. */
    u8 cellBytes[8128] = {0};
    u8 *dims = &cellBytes[128];
    LibImageInfo info;
    SpriteTexture *tex;
    s32 pow2Width;
    s32 pow2Height;
    u32 cellCount;
    u32 packedBytes;
    u32 ret1078;
    u32 ret10bc;
    u32 rv;
    s32 widthTexels;
    u16 stride;
    u32 rowPad;
    u32 rowLen;
    f32 texW;
    f32 texH;
    s32 texelCount;
    u32 cell;
    u32 column;
    u32 bitsLeft;
    u8 *bits;
    u8 byte;
    u16 *dot;
    u16 mask;
    s32 uploaded;

    Sdk_BiosFontGetGlyphSize((s32)param_r5, (s32)param_r6, dims);
    Mem_Zero(&info, (u32)sizeof(info));
    pow2Height = (s32)pow2ge((u32)dims[1] + 1u);
    pow2Width = (s32)pow2ge((u32)dims[0] + 1u);

    tex = (SpriteTexture *)Mem_AllocAligned((u32)sizeof(SpriteTexture));
    if (tex != NULL) {
        Mem_Zero(tex, (u32)sizeof(SpriteTexture));
    }
    if (tex != NULL) {
        if (g_renderMode != RENDER_MODE_PVR
            || Texture_CreateEmpty(tex, &info, pow2Width, pow2Height, 1) == 0) {
            Mem_FreeAligned(tex);
            tex = NULL;
        }
    }
    *(SpriteTexture **)image = tex;
    if (tex == NULL) {
        return 0u;
    }

    cellCount = (u32)dims[0] * (u32)dims[1];
    packedBytes = (u32)Shc_DivS32(8, (s32)cellCount);
    ret1078 = call_fn_8c0c1078();
    ret10bc = call_fn_8c0c10bc((s32)param_r5, param_r6);
    do {
        rv = call_fn_8c0c108c();
    } while (rv != 0u);
    Mem_Copy(cellBytes, (const void *)(uintptr_t)(ret10bc + ret1078), packedBytes);
    Sdk_BiosFontUnlock();

    /* Row padding: texture width minus the map columns (read after the copy). */
    tex = *(SpriteTexture **)image;
    widthTexels = sh4_ftrc(texture_width(tex));
    rowPad = (u32)widthTexels - (u32)dims[0];
    stride = (u16)widthTexels;
    dot = texels + stride + 1;

    tex = *(SpriteTexture **)image;
    texW = texture_width(tex);
    texH = texture_height(tex);
    texelCount = sh4_ftrc(texW * texH);
    Mem_Zero(texels, (u32)texelCount << 1u);

    rowLen = dims[0];
    bitsLeft = 1u;
    column = 0u;
    bits = cellBytes;
    byte = 0u;
    for (cell = 0u; cell < cellCount; cell++) {
        bitsLeft = bitsLeft - 1u;
        if (bitsLeft == 0u) {
            byte = *bits;
            bits++;
            bitsLeft = 8u;
        }
        mask = 0u;
        if ((byte & 0x80u) != 0u) {
            mask = 0xffffu;
        }
        plot_cell(dot, mask, stride);
        dot++;
        column++;
        if ((s32)column >= (s32)rowLen) {
            column = 0u;
            dot += rowPad;
        }
        byte = (u8)(byte << 1u);
    }

    tex = *(SpriteTexture **)image;
    uploaded = 0;
    if (tex != NULL && g_renderMode == RENDER_MODE_PVR) {
        uploaded = Texture_Upload(tex, texels);
    }

    if (uploaded != 0) {
        tex = *(SpriteTexture **)image;
        *(u32 *)(image + 36) = param_r6;
        *(f32 *)(image + 4) = 0.0f;
        *(f32 *)(image + 8) = 0.0f;
        *(f32 *)(image + 12) = (f32)(s32)((u32)dims[0] + 1u) / texture_width(tex);
        tex = *(SpriteTexture **)image;
        *(f32 *)(image + 16) = (f32)(s32)((u32)dims[1] + 1u) / texture_height(tex);
        *(f32 *)(image + 20) = 0.0f;
        *(f32 *)(image + 24) = 0.0f;
        return 1u;
    }

    tex = *(SpriteTexture **)image;
    if (tex != NULL) {
        if (g_renderMode == RENDER_MODE_PVR) {
            Texture_FreeSurface(tex);
        }
        Mem_FreeAligned(tex);
    }
    *(SpriteTexture **)image = NULL;
    return 0u;
}
