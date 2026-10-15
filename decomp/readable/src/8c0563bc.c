#include "game.h"

/* Returns the texture called name, loading it into a new block when the render mode is PVR. In
 * TEXCACHE_MODE_TEXTURE, name is already a SpriteTexture: it is returned as is. out_size, when not NULL,
 * receives the texture's VRAM size (0 unless the render mode is PVR). */
SpriteTexture *TexCache_Load(const char *name, u32 *out_size, s32 mode)
{
    SpriteTexture *texture;
    s32 loaded;
    u32 vram_size;

    if (mode == TEXCACHE_MODE_TEXTURE) {
        texture = (SpriteTexture *)name;
        if (out_size != 0) {
            vram_size = 0;
            if (texture != 0 && g_renderMode == RENDER_MODE_PVR) {
                vram_size = TEX_VRAM_SIZE(texture);
            }
            *out_size = vram_size;
        }
        return texture;
    }

    texture = (SpriteTexture *)Mem_AllocAligned(SPRITE_TEXTURE_SIZE);
    if (texture != 0) {
        Mem_Zero(texture, SPRITE_TEXTURE_SIZE);
    }

    loaded = 0;
    if (texture != 0 && g_renderMode == RENDER_MODE_PVR) {
        loaded = Texture_LoadImage(texture, name, (u32)mode);
    }

    if (loaded == 0) {
        Mem_FreeAligned(texture);
        return 0;
    }

    if (out_size != 0) {
        vram_size = 0;
        if (g_renderMode == RENDER_MODE_PVR) {
            vram_size = TEX_VRAM_SIZE(texture);
        }
        *out_size = vram_size;
    }
    return texture;
}
