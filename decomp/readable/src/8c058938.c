#include "game.h"

/* Converts the 16-bit pixels at src (one row per texture row) to ARGB8888 in dst. The channel masks follow the
 * texture's alpha mode: RGB565, ARGB1555 or ARGB4444. */
void Texture_UnpackPixels(SpriteTexture *tex, const u16 *src, u32 *dst)
{
    s32 width = sh4_ftrc(tex->width);
    s32 height = sh4_ftrc(tex->height);
    u32 redMask;
    u32 greenMask;
    u32 blueMask;
    u32 alphaMask;

    if (tex->has_alpha == TEX_ALPHA_NONE) {
        redMask = 0xf800u;
        greenMask = 0x07e0u;
        blueMask = 0x001fu;
        alphaMask = 0;
    } else if (tex->has_alpha == TEX_ALPHA_1BIT) {
        redMask = 0x7c00u;
        greenMask = 0x03e0u;
        blueMask = 0x001fu;
        alphaMask = 0x8000u;
    } else {
        redMask = 0x0f00u;
        greenMask = 0x00f0u;
        blueMask = 0x000fu;
        alphaMask = 0xf000u;
    }

    Lib_PixelsConvertToArgb8888(dst, width, (const u8 *)src, width * 2, width, height, 16, redMask, greenMask,
                                blueMask, alphaMask);
}
