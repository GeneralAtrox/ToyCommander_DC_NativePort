#include "game.h"

/* Frees a decoded image unless the image is kept in memory (g_texImageInMemory). */
static void Texture_ReleaseImage(u32 *image)
{
    if (g_texImageInMemory == 0) {
        Mem_FreeAligned(image);
    }
}

/* Decodes the image called name into tex's surface and uploads it as a texture. The decoded image and the
 * converted pixels are kept in globals until the next load. Returns 0 if the load fails. */
s32 Texture_LoadImage(SpriteTexture *tex, const char *name, u32 flags)
{
    LibImageInfo info = {0};
    u32 *image;
    u16 *converted = NULL;
    u16 *pixels;
    void *lastImage;

    image = Lib_ImageLoad(name, &info, (s32)flags);
    if (image == NULL) {
        return 0;
    }

    if (Texture_CreateSurface(tex, &info, flags) == 0) {
        Texture_ReleaseImage(image);
        return 0;
    }

    if (info.unknown_1c != 0) {
        /* Pixels already in texture format; their pointer is in info.rawFlag. */
        pixels = (u16 *)(uintptr_t)info.rawFlag;
    } else {
        converted = Texture_ConvertPixels(tex, image, info.punchThrough);
        if (converted == NULL) {
            Texture_ReleaseImage(image);
            return 0;
        }
        pixels = converted;
        Mem_FreeAligned(image);
        image = NULL;
    }

    while (Pvr_TextureQueueBusy() != 0) {
    }

    Cache_WriteBack(pixels, ((u32)info.width * (u32)info.height) << 1);
    kmLoadTexture(TEX_SURFACE(tex), pixels);

    lastImage = g_texLastImage;
    if (lastImage != NULL) {
        Mem_FreeAligned(lastImage);
    }
    if (g_texImageInMemory == 0) {
        g_texLastImage = image;
    } else {
        g_texLastImage = NULL;
    }

    if (g_texConvertedPixels != NULL) {
        Mem_FreeAligned(g_texConvertedPixels);
    }
    g_texConvertedPixels = converted;
    return 1;
}
