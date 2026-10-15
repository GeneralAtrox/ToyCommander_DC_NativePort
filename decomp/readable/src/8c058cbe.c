#include "game.h"

/* Creates an empty texture. Without an image info, the size comes from the screen's image info, clamped to the
 * requested size (unsigned comparison). */
s32 Texture_CreateEmpty(SpriteTexture *tex, LibImageInfo *info, s32 width, s32 height, s32 alpha)
{
    LibImageInfo screenInfo;

    if (info != NULL) {
        info->width = width;
        info->height = height;
        return Texture_CreateSurface(tex, info, (u32)alpha);
    }

    if (Texture_GetScreenImageInfo(&screenInfo) == 0) {
        return 0;
    }
    if (alpha != 0) {
        screenInfo.punchThrough = 1;
    }
    if ((u32)screenInfo.width >= (u32)width) {
        screenInfo.width = width;
    }
    if ((u32)screenInfo.height >= (u32)height) {
        screenInfo.height = height;
    }
    return Texture_CreateSurface(tex, &screenInfo, (u32)alpha);
}
