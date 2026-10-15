#include "game.h"

/* The smallest power of two that is at least value. */
static u32 Texture_PowerOfTwoAtLeast(u32 value)
{
    u32 result = 1;

    while (result < value) {
        result <<= 1;
    }
    return result;
}

/* Size code of a power-of-two edge: 0x10 is 1, TEX_SIZE_MAX is 7. Any other size is 0. */
static u32 Texture_SizeCode(u32 size)
{
    u32 code = 1;
    u32 edge = 0x10;

    while (edge <= (u32)TEX_SIZE_MAX) {
        if (size == edge) {
            return code;
        }
        edge <<= 1;
        code++;
    }
    return 0;
}

/* Converts an image dimension to float. The dimension is unsigned, so a negative s32 gets 2^32 added. */
static f32 Texture_DimensionToFloat(u32 value)
{
    f32 result = (f32)(s32)value;

    if (0.0f > result) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Creates the Kamui surface for an image and fills in the texture's size, format and memory use.
 * Returns 1 on success. On failure, sets g_fileError and g_fileErrorText and returns 0. */
s32 Texture_CreateSurface(SpriteTexture *tex, const LibImageInfo *info, u32 flags)
{
    u32 formatCode;
    u32 type;
    u32 widthPow2;
    u32 heightPow2;

    switch (info->punchThrough) {
    case 0:
        formatCode = 1;
        tex->has_alpha = TEX_ALPHA_NONE;
        break;
    case 1:
        formatCode = 0;
        tex->has_alpha = TEX_ALPHA_1BIT;
        break;
    default:
        formatCode = 2;
        tex->has_alpha = TEX_ALPHA_4BIT;
        break;
    }

    if (info->unknown_1c == 0) {
        type = formatCode | KM_TEXTYPE_TWIDDLED;
    } else {
        type = info->unknown_1c;
    }

    /* Only a square power-of-two image keeps the twiddled type; other sizes use the rectangle type. */
    widthPow2 = Texture_PowerOfTwoAtLeast((u32)info->width);
    heightPow2 = Texture_PowerOfTwoAtLeast((u32)info->height);
    if ((u32)info->width != widthPow2 || (u32)info->height != heightPow2) {
        type |= KM_TEXTYPE_RECTANGLE;
        Km_SetFlag8Value((u32)info->width);
    }

    if (kmCreateTextureSurface(TEX_SURFACE(tex), (u32)info->width, (u32)info->height, type) != 0) {
        g_fileError = TEX_ERR_CANT_CREATE_SURFACE;
        sprintf(g_fileErrorText, g_strErrCantCreateSurface, g_strTexErrDetail);
        return 0;
    }

    tex->width = Texture_DimensionToFloat((u32)info->width);
    tex->height = Texture_DimensionToFloat((u32)info->height);

    Shc_BitfieldStore(Texture_SizeCode(widthPow2), 0x1a03, &tex->tsp_size);
    Shc_BitfieldStore(Texture_SizeCode(heightPow2), 0x1d03, &tex->tsp_size);

    tex->tcw = TEX_SURFACE_FLAGS(tex) & TEX_TCW_KEEP_MASK;
    Shc_BitfieldStore((TEX_PIXEL_FORMAT(tex) & TEX_PIXEL_FORMAT_MASK) >> TEX_PIXEL_FORMAT_SHIFT, 0x203, &tex->tcw);
    Shc_BitfieldStore(TEX_VRAM_ADDR(tex) >> 3, 0xb15, &tex->tcw);

    tex->load_flags = flags;
    tex->mem_size = TEX_VRAM_SIZE(tex);
    g_textureMemUsed += tex->mem_size;
    return 1;
}
