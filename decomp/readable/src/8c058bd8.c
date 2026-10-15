#include "game.h"

/* Reads a texture's pixels back into dst through its Kamui surface. Only for textures not yet created
 * (surface flags 0). Waits for the PVR queue to go idle before and after the read. Returns 1 on success. */
s32 Texture_ReadPixels(SpriteTexture *tex, void *dst)
{
    s32 result;

    if (TEX_SURFACE_FLAGS(tex) != 0) {
        return 0;
    }
    while (Pvr_TextureQueueBusy() != 0) {
    }
    result = Km_ReadSurface(dst, TEX_SURFACE(tex));
    if (result != 0) {
        return 0;
    }
    while (Pvr_TextureQueueBusy() != 0) {
    }
    return 1;
}
