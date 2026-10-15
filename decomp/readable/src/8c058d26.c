#include "game.h"

/* Releases a texture's Kamui surface and takes its VRAM size off the texture memory total. */
void Texture_FreeSurface(SpriteTexture *tex)
{
    u32 vramSize = TEX_VRAM_SIZE(tex);

    g_textureMemUsed -= vramSize;
    kmFreeTexture(TEX_SURFACE(tex));
}
