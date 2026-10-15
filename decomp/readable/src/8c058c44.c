#include "game.h"

/* Reads the texture's pixels into a temporary buffer of width * height * (depth word + 1) bytes and unpacks them
 * into dst. Returns 1 when the pixels were unpacked; if the buffer cannot be allocated, records an error. */
s32 Texture_ReadArgb(SpriteTexture *tex, u32 *dst)
{
    u32 width = (u32)sh4_ftrc(tex->width);
    u32 height = (u32)sh4_ftrc(tex->height);
    u32 depthPlusOne = *(u32 *)((u8 *)tex + 0x0c) + 1u;
    u32 size = depthPlusOne * height * width;
    void *pixels = Mem_AllocAligned(size);
    s32 result = 0;

    if (pixels != NULL) {
        if (Texture_ReadPixels(tex, pixels) != 0) {
            Texture_UnpackPixels(tex, (const u16 *)pixels, dst);
            result = 1;
        }
        Mem_FreeAligned(pixels);
    } else {
        *(u32 *)((u8 *)g_fsCurDir + 0x218) = 1u;
        sprintf(g_fsCurDir + 0x21c, NULL);
    }

    return result;
}
