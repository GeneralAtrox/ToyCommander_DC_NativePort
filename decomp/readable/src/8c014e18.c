#include "game.h"

/* Width of a texture in pixels; 0 when there is no texture. */
f32 Texture_GetWidth(SpriteTexture *tex)
{
    if (tex == NULL) {
        return 0.0f;
    }
    return tex->width;
}
