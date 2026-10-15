#include "game.h"

/* Loads an image file (or uses nameOrData as the image data when g_texImageInMemory is set) and decodes it.
 * PVRT is tried first (its pixels stay in the file), then BMP and PIC, which return new ARGB8888 pixels.
 * Returns the pixels, or 0 on failure. */
u32 *Lib_ImageLoad(const char *nameOrData, LibImageInfo *info, s32 blackIsTransparent)
{
    u32 scanFlags[2]; /* [0]: a pixel has partial alpha; [1]: blackIsTransparent */
    void *data;
    u32 *pixels;
    u32 pixelCount;
    u32 hasTransparentPixel;
    u32 hasOpaquePixel;
    u32 i;

    scanFlags[1] = (u32)blackIsTransparent;
    g_fileError = FILE_ERR_NONE;
    info->unknown_18 = 0u;
    info->unknown_1c = 0u;
    info->rawFlag = 0u;

    if (g_texImageInMemory == 0u) {
        data = File_LoadMalloc(nameOrData);
    } else {
        data = (void *)nameOrData;
    }
    if (data == 0) {
        return 0;
    }

    pixels = Lib_ImageDecodePvr(data, info);
    if (pixels != 0) {
        return pixels;
    }

    pixels = Lib_ImageDecodeBmp(data, info);
    if (pixels == 0) {
        pixels = Lib_ImageDecodePic(data, info);
    }
    if (g_texImageInMemory == 0u) {
        Mem_FreeAligned(data);
    }
    if (pixels == 0) {
        if (g_fileError == FILE_ERR_NONE) {
            g_fileError = LIB_IMAGE_ERR_UNKNOWN_FORMAT;
            sprintf(g_fileErrorText, g_strImageUnknownFormat, g_strImageLoadNoName);
        }
        return 0;
    }

    if (info->rawFlag != 0u) {
        return pixels;
    }

    /* Scan the alpha bytes: fully transparent, fully opaque, or partial. */
    scanFlags[0] = 0u;
    hasTransparentPixel = 0u;
    hasOpaquePixel = 0u;
    pixelCount = (u32)info->width * (u32)info->height;
    for (i = 0u; i < pixelCount; i++) {
        u32 alpha = pixels[i] & LIB_IMAGE_ALPHA_MASK;

        if (alpha == 0u) {
            hasTransparentPixel = 1u;
        } else if (alpha == LIB_IMAGE_ALPHA_MASK) {
            hasOpaquePixel = 1u;
        } else {
            scanFlags[0] = 1u;
            break;
        }
    }
    if (scanFlags[0] != 0u) {
        hasOpaquePixel = 1u;
        hasTransparentPixel = 1u;
    }

    /* Black pixels become transparent; the rest become opaque unless the image already has opaque pixels. */
    if (scanFlags[1] != 0u) {
        for (i = 0u; i < pixelCount; i++) {
            u32 rgb = pixels[i] & LIB_IMAGE_RGB_MASK;

            if (rgb == 0u) {
                pixels[i] = 0u;
            } else if (hasOpaquePixel == 0u) {
                pixels[i] = rgb | LIB_IMAGE_ALPHA_MASK;
            }
        }
        hasOpaquePixel = 1u;
        hasTransparentPixel = 1u;
    }

    if (scanFlags[0] == 0u) {
        if (hasTransparentPixel != 0u && hasOpaquePixel != 0u) {
            info->punchThrough = 1;
        } else {
            info->punchThrough = 0;
        }
    }
    return pixels;
}
