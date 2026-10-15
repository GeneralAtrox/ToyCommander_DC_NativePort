#include "game.h"

/* Reloads a cached texture. While the texture pool is idle the old surface is freed (PVR mode only) and the
 * record's first 0x28 bytes are zeroed. source is either the image name or a pair of words whose second word
 * is the name when the first is 0. The image is loaded only in PVR mode; out_size, if given, gets the
 * texture's VRAM size. */
SpriteTexture *TexCache_Reload(SpriteTexture *tex, const void *source, u32 *out_size)
{
    u32 saved_image_in_memory = g_texImageInMemory;
    const u32 *source_words = (const u32 *)source;
    const char *name = (const char *)source;
    u32 load_flags = 0;
    u32 vram_size = 0;

    if (g_texturePoolBusy == 0 && tex != 0) {
        if (g_renderMode == RENDER_MODE_PVR) {
            Texture_FreeSurface(tex);
        }
        Mem_Zero(tex, 0x28u);
    }

    if (source_words[0] == 0) {
        g_texImageInMemory = 1;
        name = (const char *)(uintptr_t)source_words[1];
    } else {
        g_texImageInMemory = 0;
    }

    if (tex != 0) {
        load_flags = tex->load_flags;
    }

    if (tex != 0 && g_renderMode == RENDER_MODE_PVR) {
        Texture_LoadImage(tex, name, load_flags);
    }

    g_texImageInMemory = saved_image_in_memory;

    if (out_size != 0) {
        if (tex != 0 && g_renderMode == RENDER_MODE_PVR) {
            vram_size = TEX_VRAM_SIZE(tex);
        }
        *out_size = vram_size;
    }

    return tex;
}
