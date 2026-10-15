#include "game.h"

/* Creates a texture pool entry: a zeroed SpriteTexture that is created from the arguments and, when the renderer
 * is PVR, registered in g_texturePool. Returns NULL when a step fails (the texture is then freed). */
void *TexturePool_CreateEntry(u32 arg0, u32 arg1, u32 arg2, u32 arg3)
{
    SpriteTexture *tex;

    tex = (SpriteTexture *)Mem_AllocAligned(SPRITE_TEXTURE_SIZE);
    if (tex == NULL) {
        return NULL;
    }
    Mem_Zero(tex, SPRITE_TEXTURE_SIZE);

    if (g_renderMode == RENDER_MODE_PVR &&
        Texture_CreateEmpty(tex, (LibImageInfo *)(uintptr_t)arg0, (s32)arg1, (s32)arg2, (s32)arg3) != 0) {
        Lib_CacheAcquire((LibCache *)g_texturePool, (u32)(uintptr_t)tex, 2);
        return tex;
    }

    Mem_FreeAligned(tex);
    return NULL;
}
