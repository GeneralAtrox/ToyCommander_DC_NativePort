#include "game.h"

/* Waits for the render queue to go idle, writes the texture's pixels back to memory, loads them into the
 * Kamui surface at tex, then frees the previously uploaded image buffers. Returns 1 when kmLoadTexture fails. */
s32 Texture_Upload(SpriteTexture *tex, const void *pixels)
{
    s32 loadResult;
    s32 byteCount;
    f32 area;
    void *lastImage;
    u16 *convertedPixels;

    while (Pvr_TextureQueueBusy() != 0) {
    }

    area = tex->width * tex->height * 2.0f;
    if (!(2147483648.0f > area)) {
        area = area - 4294967296.0f;
    }
    byteCount = sh4_ftrc(area);

    Cache_WriteBack(pixels, (u32)byteCount);
    loadResult = kmLoadTexture((KMSURFACEDESC *)tex->surface, pixels);

    lastImage = g_texLastImage;
    if (lastImage != 0) {
        Mem_FreeAligned(lastImage);
        g_texLastImage = 0;
    }

    convertedPixels = g_texConvertedPixels;
    if (convertedPixels != 0) {
        Mem_FreeAligned(convertedPixels);
        g_texConvertedPixels = 0;
    }

    return loadResult == 0;
}
