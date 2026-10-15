#include "game.h"

/* Frees the render texture if one is owned. The surface is released first, but only in PVR render mode. */
void Pvr_FreeRenderTexture(void)
{
    SpriteTexture *tex;

    if (g_renderTextureOwned == 0) {
        return;
    }

    tex = g_renderTexture;
    if (tex != 0) {
        if (g_renderMode == RENDER_MODE_PVR) {
            Texture_FreeSurface(tex);
        }
        Mem_FreeAligned(tex);
        g_renderTexture = 0;
    }

    g_renderTextureOwned = 0;
}
