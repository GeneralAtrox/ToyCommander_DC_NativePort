#include "game.h"

/* Height of a sprite texture in texels; 0 for a NULL texture. */
f32 Texture_GetHeight(SpriteTexture *tex)
{
    if (tex == NULL) {
        return 0.0f;
    }
    return tex->height;
}
