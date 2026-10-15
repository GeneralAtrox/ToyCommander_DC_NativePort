#include "game.h"

/* Converts an ARGB image to the texture's pixel format, writes the pixels back to memory and loads them as the
 * texture's Kamui surface. Returns 1 if the surface loaded, else 0. */
s32 Texture_UploadArgb(SpriteTexture *tex, const u32 *argb)
{
    u16 *pixels;
    f32 byte_size_f;
    s32 byte_size;
    s32 loaded = 0;

    pixels = Texture_ConvertPixels(tex, argb, (s32)tex->has_alpha);
    if (pixels == NULL) {
        return 0;
    }

    while (Pvr_TextureQueueBusy() != 0) {
    }

    /* Pixels are 16 bits each. Sizes from 2^31 up are shifted down by 2^32 before the conversion. */
    byte_size_f = tex->width * tex->height;
    byte_size_f = byte_size_f * 2.0f;
    if (!(2147483648.0f > byte_size_f)) {
        byte_size_f = byte_size_f - 4294967296.0f;
    }
    byte_size = sh4_ftrc(byte_size_f);
    Cache_WriteBack(pixels, (u32)byte_size);

    if (kmLoadTexture((KMSURFACEDESC *)tex->surface, pixels) == 0) {
        loaded = 1;
    }

    if (g_texLastImage != NULL) {
        Mem_FreeAligned(g_texLastImage);
        g_texLastImage = NULL;
    }
    if (g_texConvertedPixels != NULL) {
        Mem_FreeAligned(g_texConvertedPixels);
    }
    g_texConvertedPixels = pixels;

    return loaded;
}
