#include "game.h"

/* Frees a cached texture: releases its surface first when the PVR renderer is active, then the block. */
void TexCache_Free(SpriteTexture *tex)
{
    if (tex == NULL) {
        return;
    }
    if (g_renderMode == RENDER_MODE_PVR) {
        Texture_FreeSurface(tex);
    }
    Mem_FreeAligned(tex);
}
