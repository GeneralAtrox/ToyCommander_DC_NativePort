#include "game.h"

/* Releases a cached texture: frees its surface when the PVR renderer is active, then clears its 0x28-byte header. */
void TexCache_Unload(SpriteTexture *tex)
{
    if (tex == 0) {
        return;
    }
    if (g_renderMode == RENDER_MODE_PVR) {
        Texture_FreeSurface(tex);
    }
    Mem_Zero(tex, 0x28);
}
