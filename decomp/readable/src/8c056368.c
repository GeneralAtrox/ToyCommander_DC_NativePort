#include "game.h"

/* Loads a texture image from memory through Texture_LoadImage, but only in PVR render mode.
 * g_texImageInMemory is set to 1 for the duration of the load and then restored. */
u32 Texture_LoadFromMemory(SpriteTexture *tex, const void *image, u32 flags)
{
    u32 savedImageInMemory;
    u32 result = 0;

    savedImageInMemory = g_texImageInMemory;
    g_texImageInMemory = 1;
    if (tex != 0 && g_renderMode == RENDER_MODE_PVR) {
        result = (u32)Texture_LoadImage(tex, (const char *)image, flags);
    }
    g_texImageInMemory = savedImageInMemory;
    return result;
}
