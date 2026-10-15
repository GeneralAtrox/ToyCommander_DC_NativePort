#include "game.h"

/* Converts the ARGB8888 pixels of a texture into a 16-bit buffer of the texture's size. alpha_bits picks the
 * layout: 0 = RGB565, 1 = ARGB1555, anything else = ARGB4444. Returns NULL and records the error when the
 * buffer cannot be allocated. */
u16 *Texture_ConvertPixels(SpriteTexture *tex, const void *pixels, s32 alpha_bits)
{
    f32 area;
    u32 width;
    u32 height;
    u32 red_mask;
    u32 green_mask;
    u32 blue_mask;
    u32 alpha_mask;
    u8 *buffer;

    area = tex->width * tex->height;
    buffer = (u8 *)Mem_AllocAligned((u32)sh4_ftrc(area) << 1);
    if (buffer == NULL) {
        g_fileError = 1;
        sprintf(g_fileErrorText, g_strErrNotEnoughMem, (u32)(uintptr_t)g_strTexErrDetail,
                (u32)(uintptr_t)pixels, alpha_bits);
        return NULL;
    }

    width = (u32)sh4_ftrc(tex->width);
    height = (u32)sh4_ftrc(tex->height);

    if (alpha_bits == 0) {
        alpha_mask = 0x0u;
        red_mask = 0xf800u;
        green_mask = 0x7e0u;
        blue_mask = 0x1fu;
    } else if (alpha_bits == 1) {
        alpha_mask = 0x8000u;
        red_mask = 0x7c00u;
        green_mask = 0x3e0u;
        blue_mask = 0x1fu;
    } else {
        alpha_mask = 0xf000u;
        red_mask = 0xf00u;
        green_mask = 0xf0u;
        blue_mask = 0xfu;
    }

    Lib_PixelsConvertArgb8888(buffer, (s32)(width << 1), (s32)width, (s32)height, 16,
                              red_mask, green_mask, blue_mask, alpha_mask,
                              (const u32 *)pixels, (s32)width);
    return (u16 *)buffer;
}
