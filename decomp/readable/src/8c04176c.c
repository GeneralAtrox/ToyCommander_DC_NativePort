#include "game.h"

/* Frees the system textures: releases each surface when the renderer is PVR, clears the
 * texture headers (up to width), then gives the resource buffer back its packed-data end. */
void Ghq_FreeSysTextures(void)
{
    SpriteTexture *tex;
    s32 remaining;

    if (g_sysTexturesLoaded == 0) {
        return;
    }
    tex = g_sysTextures;
    if (tex != NULL) {
        remaining = g_sysTextureCount;
        while (remaining > 0) {
            if (tex != NULL) {
                if (g_renderMode == RENDER_MODE_PVR) {
                    Texture_FreeSurface(tex);
                }
                Mem_Zero(tex, 0x28);
            }
            remaining -= 1;
            tex += 1;
        }
    }
    g_resBufCur = g_sysTexPackEnd;
    g_sysTexturesLoaded = 0;
}
